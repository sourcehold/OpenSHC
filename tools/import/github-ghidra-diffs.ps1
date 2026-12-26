<#
.SYNOPSIS
    Lists, per pull request, the generated-header changes that still have to be made in Ghidra.

.DESCRIPTION
    Diffs the generated headers of each PR head against its merge-base with main and lists the changes per type:
    struct fields by offset, enum values, method and function declarations, typedefs and globals. Includes, usings
    and resolver flags are left out because the exporter derives them; a header the parser does not understand is
    shown as a raw diff.

    A change counts as done once the headers in the working tree have it, so re-running the script after the Ghidra
    export shows what is still missing. Ready PRs are listed before drafts.

    Per PR: make the changes in Ghidra, export the headers (reimport-ghidra.ps1), re-run this script, then
        git add src/OpenSHC
        git commit -m "upstream ghidra changes for pr #<number>"

.EXAMPLE
    .\tools\import\github-ghidra-diffs.ps1
.EXAMPLE
    .\tools\import\github-ghidra-diffs.ps1 -Pr 528 -NoFetch
#>
param(
    # Only these PR numbers (the state, draft and branch filters are then ignored)
    [int[]]$Pr = @(),
    [string]$Repo = "sourcehold/OpenSHC",
    # The git remote of $Repo, used to fetch refs/pull/<number>/head
    [string]$Remote = "origin",
    [string]$Base = "main",
    [ValidateSet("open", "merged", "closed", "all")]
    [string]$State = "open",
    [int]$Limit = 100,
    [ValidateSet("include", "exclude", "only")]
    [string]$Drafts = "include",
    # Only PRs whose branch starts with this, e.g. "reimpl/"
    [string]$BranchPrefix = "",
    # Reuse the PR refs fetched by an earlier run
    [switch]$NoFetch,
    # No red/green, e.g. when saving the output to a file
    [switch]$NoColor
)

$ErrorActionPreference = "Stop"
[Console]::OutputEncoding = [Text.Encoding]::UTF8
$RefPrefix = "refs/ghidra-diffs/pr"

function Invoke-WithRetry([scriptblock]$Action, [string]$What) {
    for ($i = 1; ; $i++) {
        $out = & $Action
        if ($LASTEXITCODE -eq 0) { return $out }
        if ($i -ge 3) { throw "$What failed" }
        Write-Warning "$What failed, retrying"
        Start-Sleep -Seconds (3 * $i)
    }
}

function Get-GitText([string]$Rev, [string]$Path) {
    if (-not $Path) { return $null }
    $out = git show "${Rev}:$Path" 2>$null
    if ($LASTEXITCODE -ne 0) { return $null }
    return ($out -join "`n")
}

function Get-WorkingTreeText([string]$Path) {
    if (-not (Test-Path -PathType Leaf $Path)) { return $null }
    return ((Get-Content -Raw $Path) -replace "`r", "").TrimEnd("`n")
}

function Test-Generated([string]$Text) {
    return ($null -ne $Text) -and ($Text -match "THIS FILE IS AUTO GENERATED")
}

function Format-Statement([string]$Text) {
    return ($Text -replace '\s+', ' ' -replace '\(\s+', '(' -replace '\s+\)', ')' -replace '\s*,\s*', ', ').Trim()
}

function Get-Entity($Model, [string]$Kind, [string]$Name, [string]$Short = $Name) {
    $key = "$Kind $Name"
    if (-not $Model.Contains($key)) {
        $Model[$key] = [pscustomobject]@{ Kind = $Kind; Name = $Name; Short = $Short; Items = [ordered]@{} }
    }
    return $Model[$key]
}

# A unique key per item, so overloads and union members at one offset do not overwrite each other
function Add-Item($Dict, [string]$Key, [string]$Value) {
    $k = $Key
    for ($i = 2; $Dict.Contains($k); $i++) { $k = "$Key #$i" }
    $Dict[$k] = $Value
}

function Join-Name($Namespaces, [string]$Name) {
    $parts = @($Namespaces | Where-Object { $_ -ne "OpenSHC" }) + @($Name | Where-Object { $_ })
    if ($parts.Count -eq 0) { return "OpenSHC" }
    return ($parts -join "::")
}

# Reads a generated header into entities (struct, union, class, enum, typedef, global, functions of a namespace),
# each with the items Ghidra holds for it: the size, fields keyed by offset, enum values and method declarations.
function Read-Header([string]$Text) {
    $model = [ordered]@{}
    if ($null -eq $Text) { return $model }
    $ns = [System.Collections.Generic.List[string]]::new()
    $sizes = @{}
    $cur = $null
    $pad = $null
    $buf = ""
    $inComment = $false
    $globalAddress = $null

    foreach ($line in $Text -split "`n") {
        $t = $line.Trim()
        if ($inComment) { $inComment = -not $t.Contains("*/"); continue }
        if ($t.StartsWith("/*")) { $inComment = -not $t.Contains("*/"); continue }
        if ($t -eq "" -or $t.StartsWith("#")) { continue }
        $idx = $t.IndexOf("//")
        $code = if ($idx -ge 0) { $t.Substring(0, $idx).TrimEnd() } else { $t }
        $comment = if ($idx -ge 0) { $t.Substring($idx) } else { "" }
        if ($comment -match '^// GLOBAL: \w+ 0x([0-9A-Fa-f]+)') { $globalAddress = $Matches[1].ToUpper() }
        if ($code -eq "") { continue }

        if ($null -eq $cur) {
            if ($buf -eq "") {
                if ($code -match '^namespace (\w+) \{$') { $ns.Add($Matches[1]); continue }
                if ($code -eq "}") { if ($ns.Count) { $ns.RemoveAt($ns.Count - 1) }; continue }
                if ($code -match '^(?:typedef )?(struct|union|enum|class) (\w+)[^{]*\{$') {
                    $cur = Get-Entity $model $Matches[1] (Join-Name $ns $Matches[2]) $Matches[2]
                    $pad = $null
                    continue
                }
            }
            $buf = "$buf $code".Trim()
            if (-not $buf.EndsWith(";")) { continue }
            $stmt = Format-Statement $buf
            $buf = ""
            if ($stmt -match '^(using |MACRO_STRUCT_INSTANCE)') { continue }
            if ($stmt -match '^static_assert_cpp98_obj\(sizeof\((\w+)\) ?== ?(\d+)') { $sizes[$Matches[1]] = [long]$Matches[2]; continue }
            if ($stmt -match '^MACRO_STRUCT_RESOLVER\((.+), \w+, Address::\w+?_0x([0-9A-Fa-f]+)\) ?(\w+);$') {
                $e = Get-Entity $model "global" ("0x" + $Matches[2].ToUpper())
                $e.Items["name"] = $Matches[3]
                $e.Items["type"] = $Matches[1]
                continue
            }
            if ($globalAddress -and $stmt -match '^extern (.+?) ?(\w+)((?:\[\d+\])*);$') {
                $e = Get-Entity $model "global" "0x$globalAddress"
                $e.Items["name"] = $Matches[2]
                $e.Items["type"] = $Matches[1] + $Matches[3]
                continue
            }
            if ($stmt -match '^typedef ([^()]+) (\w+);$') {
                (Get-Entity $model "typedef" (Join-Name $ns $Matches[2]) $Matches[2]).Items["type"] = $Matches[1]
                continue
            }
            if ($stmt -notmatch '^typedef ' -and $stmt -match '^[^(]*?(\w+) ?\(') {
                Add-Item (Get-Entity $model "functions in namespace" (Join-Name $ns "")).Items "$($Matches[1])()" $stmt
                continue
            }
            Add-Item (Get-Entity $model "declarations in namespace" (Join-Name $ns "")).Items $stmt $stmt
            continue
        }

        if ($buf -eq "" -and $code -match '^\}\s*\w*\s*;$') { $cur = $null; continue }
        if ($buf -eq "" -and $code -match '^(public|private|protected):$') { continue }
        if ($cur.Kind -eq "enum") {
            if ($code -match '^(\w+)\s*(?:=\s*(.+?))?\s*,?$') { Add-Item $cur.Items $Matches[1] ([string]$Matches[2]) }
            continue
        }
        $buf = "$buf $code".Trim()
        if (-not $buf.EndsWith(";")) { continue }
        $stmt = Format-Statement $buf
        $buf = ""
        if ($comment -match '0x([0-9A-Fa-f]+) length: (\d+)') {
            $offset = [Convert]::ToInt64($Matches[1], 16)
            $length = [long]$Matches[2]
            if ($stmt -match '^undefined\d* padding_') {
                # Ghidra exports a run of undefined bytes as one padding field, however the PR split it
                if ($pad -and $pad.End -eq $offset) {
                    $pad.End += $length
                    $cur.Items[$pad.Key] = "undefined[$($pad.End - $pad.Start)]"
                    continue
                }
                $pad = @{ Key = '+0x{0:X4}' -f $offset; Start = $offset; End = $offset + $length }
                Add-Item $cur.Items $pad.Key "undefined[$length]"
                continue
            }
            $pad = $null
            Add-Item $cur.Items ('+0x{0:X4}' -f $offset) $stmt.TrimEnd(";").TrimEnd()
        } elseif ($stmt -match '^[^(]*?(\w+) ?\(') {
            Add-Item $cur.Items "$($Matches[1])()" $stmt
        } else {
            Add-Item $cur.Items $stmt $stmt
        }
    }

    foreach ($e in $model.Values) {
        if ($sizes.ContainsKey($e.Short) -and $e.Kind -ne "global") { $e.Items.Insert(0, "size", ('0x{0:X}' -f $sizes[$e.Short])) }
    }
    return $model
}

function Test-SameItems($A, $B) {
    if ($null -eq $A -or $null -eq $B) { return $false }
    $a = ($A.Items.Keys | ForEach-Object { "$_=$($A.Items[$_])" }) -join "`n"
    $b = ($B.Items.Keys | ForEach-Object { "$_=$($B.Items[$_])" }) -join "`n"
    return $a -ceq $b
}

# The changes from $Old to $New; each one is done when $Current (the working tree) has the $New value
function Compare-Headers($Old, $New, $Current) {
    $keys = @($New.Keys) + @($Old.Keys | Where-Object { -not $New.Contains($_) })
    foreach ($k in $keys) {
        $o = $Old[$k]
        $n = $New[$k]
        $c = $Current[$k]
        if ($null -eq $o) {
            [pscustomobject]@{ Entity = $n; Change = "NEW"; Key = $null; Old = $null; New = $null; Done = (Test-SameItems $n $c) }
            continue
        }
        if ($null -eq $n) {
            [pscustomobject]@{ Entity = $o; Change = "REMOVED"; Key = $null; Old = $null; New = $null; Done = ($null -eq $c) }
            continue
        }
        $itemKeys = @($n.Items.Keys) + @($o.Items.Keys | Where-Object { -not $n.Items.Contains($_) })
        $itemKeys = $itemKeys | Sort-Object -Stable { if ($_ -match '^\+0x([0-9A-F]+)') { [Convert]::ToInt64($Matches[1], 16) } else { -1 } }
        foreach ($ik in $itemKeys) {
            $ov = if ($o.Items.Contains($ik)) { $o.Items[$ik] } else { $null }
            $nv = if ($n.Items.Contains($ik)) { $n.Items[$ik] } else { $null }
            if ($ov -ceq $nv) { continue }
            # Undefined bytes appearing or disappearing next to a changed field are no change of their own
            if (($null -eq $ov -or $ov -like "undefined``[*") -and ($null -eq $nv -or $nv -like "undefined``[*")) { continue }
            $cv = if ($c -and $c.Items.Contains($ik)) { $c.Items[$ik] } else { $null }
            [pscustomobject]@{ Entity = $n; Change = "changed"; Key = $ik; Old = $ov; New = $nv; Done = ($cv -ceq $nv) }
        }
    }
}

function Get-PrFiles($PrInfo) {
    $head = "$RefPrefix/$($PrInfo.number)"
    git rev-parse -q --verify "$head^{commit}" *> $null
    if ($LASTEXITCODE -ne 0) { Write-Warning "PR #$($PrInfo.number): head not fetched"; return }
    # A merged PR is reachable from main, so measure it from main as it was when it was merged
    $baseRev = if ($PrInfo.state -eq "MERGED") { $PrInfo.baseRefOid } else { "$Remote/$Base" }
    $mergeBase = git merge-base $baseRev $head

    foreach ($line in (git diff --name-status -M $mergeBase $head -- "src/OpenSHC/*.hpp" ":!*.func.hpp")) {
        $parts = $line -split "`t"
        $status = $parts[0].Substring(0, 1)
        $oldPath = if ($status -ne "A") { $parts[1] }
        $newPath = if ($status -ne "D") { $parts[-1] }
        $oldText = Get-GitText $mergeBase $oldPath
        $newText = Get-GitText $head $newPath
        if (-not (Test-Generated $oldText) -and -not (Test-Generated $newText)) { continue }
        $path = if ($newPath) { $newPath } else { $oldPath }
        $currentText = Get-WorkingTreeText $path

        $changes = @(Compare-Headers (Read-Header $oldText) (Read-Header $newText) (Read-Header $currentText))
        $raw = $null
        if ($changes.Count -eq 0 -and $newText -cne $currentText) {
            $raw = @(git diff -M $mergeBase $head -- @($oldPath, $newPath | Where-Object { $_ } | Select-Object -Unique))
            if (-not ($raw | Where-Object { $_ -match '^[+-](?![+-])' -and $_ -notmatch '^[+-]\s*(#include|using\s|//|$)' })) { $raw = $null }
        }
        if ($changes.Count -eq 0 -and -not $raw) { continue }

        # Method addresses, to find the methods in Ghidra
        $addresses = @{}
        $func = Get-GitText $head ($path -replace '\.hpp$', '.func.hpp')
        if ($func) {
            $pattern = 'MACRO_FUNCTION_RESOLVER\(.+?, ?\w+, ?Address::\w+?_0x([0-9A-Fa-f]+), ?.*?\) ?(\w+);'
            foreach ($m in [regex]::Matches(($func -replace '\s+', ' '), $pattern)) { $addresses[$m.Groups[2].Value] = "0x" + $m.Groups[1].Value }
        }

        [pscustomobject]@{
            Path      = $path
            Status    = switch ($status) { "A" { "new file" } "D" { "deleted" } "R" { "renamed from $oldPath" } default { "" } }
            Changes   = $changes
            Todo      = @($changes | Where-Object { -not $_.Done })
            Raw       = $raw
            Addresses = $addresses
        }
    }
}

$Red, $Green, $Reset = $PSStyle.Foreground.Red, $PSStyle.Foreground.Green, $PSStyle.Reset
if ($NoColor -or $PSStyle.OutputRendering -eq "PlainText" -or [Console]::IsOutputRedirected) { $Red, $Green, $Reset = "", "", "" }

function Write-File($File) {
    $suffix = if ($File.Status) { "  ($($File.Status))" } else { "" }
    Write-Output ""
    Write-Output "  $($File.Path)$suffix"
    $last = $null
    foreach ($c in $File.Todo) {
        $title = "$($c.Entity.Kind) $($c.Entity.Name)"
        if ($c.Entity.Kind -eq "global") { $title = "global $($c.Entity.Name) ($($c.Entity.Items['name']))" }
        if ($c.Change -ne "changed") {
            $color = if ($c.Change -eq "NEW") { $Green } else { $Red }
            Write-Output "    $color$($c.Change)$Reset $title"
            if ($c.Change -eq "NEW") { foreach ($k in $c.Entity.Items.Keys) { Write-Output "          $Green$k  $($c.Entity.Items[$k])$Reset" } }
            $last = $null
            continue
        }
        if ($last -ne $title) { Write-Output "    $title"; $last = $title }
        $key = $c.Key
        if ($key -match '^(\w+)\(\)$' -and $File.Addresses.ContainsKey($Matches[1])) { $key = "$key  @$($File.Addresses[$Matches[1]])" }
        Write-Output "      $key"
        Write-Output "          $Red- $(if ($null -ne $c.Old) { $c.Old } else { '(none)' })$Reset"
        Write-Output "          $Green+ $(if ($null -ne $c.New) { $c.New } else { '(removed)' })$Reset"
    }
    if ($File.Raw) {
        Write-Output "    (not recognised, raw diff:)"
        foreach ($line in $File.Raw) {
            $color = if ($line -match '^\+(?!\+\+)') { $Green } elseif ($line -match '^-(?!--)') { $Red } else { "" }
            Write-Output "      | $color$line$(if ($color) { $Reset })"
        }
    }
}

Push-Location (git rev-parse --show-toplevel)
try {
    $fields = "number,title,isDraft,state,headRefName,baseRefOid,url"
    if ($Pr.Count) {
        $prs = foreach ($number in $Pr) {
            Invoke-WithRetry { gh pr view $number --repo $Repo --json $fields } "gh pr view $number" | Out-String | ConvertFrom-Json
        }
    } else {
        $prs = Invoke-WithRetry { gh pr list --repo $Repo --base $Base --state $State --limit $Limit --json $fields } "gh pr list" |
            Out-String | ConvertFrom-Json
        $prs = $prs | Where-Object { $_.headRefName.StartsWith($BranchPrefix) }
        if ($Drafts -eq "exclude") { $prs = $prs | Where-Object { -not $_.isDraft } }
        if ($Drafts -eq "only") { $prs = $prs | Where-Object { $_.isDraft } }
    }
    $prs = @($prs | Sort-Object isDraft, number)
    if ($prs.Count -eq 0) { Write-Output "No pull requests selected."; return }

    if (-not $NoFetch) {
        $specs = @("+refs/heads/${Base}:refs/remotes/$Remote/$Base") + @($prs | ForEach-Object { "+refs/pull/$($_.number)/head:$RefPrefix/$($_.number)" })
        Invoke-WithRetry { git fetch --no-tags --quiet $Remote @specs } "git fetch" | Out-Null
    }

    $results = foreach ($p in $prs) {
        Write-Progress -Activity "Diffing generated headers" -Status "PR #$($p.number)"
        $files = @(Get-PrFiles $p)
        [pscustomobject]@{
            Pr    = $p
            Files = $files
            Todo  = ($files | ForEach-Object { $_.Todo.Count + [int][bool]$_.Raw } | Measure-Object -Sum).Sum
            Done  = ($files | ForEach-Object { $_.Changes.Count - $_.Todo.Count } | Measure-Object -Sum).Sum
        }
    }
    Write-Progress -Activity "Diffing generated headers" -Completed

    $format = "{0,-7} {1,-7} {2,-6} {3,-5} {4,-5} {5}"
    Write-Output ($format -f "PR", "State", "Draft", "Todo", "Done", "Title")
    foreach ($r in $results) {
        $draft = if ($r.Pr.isDraft) { "draft" } else { "ready" }
        Write-Output ($format -f "#$($r.Pr.number)", $r.Pr.state.ToLower(), $draft, $r.Todo, $r.Done, $r.Pr.title)
    }

    foreach ($r in $results | Where-Object { $_.Todo -gt 0 }) {
        $p = $r.Pr
        Write-Output ""
        Write-Output ("=" * 100)
        Write-Output "PR #$($p.number) [$(if ($p.isDraft) { 'DRAFT' } else { 'READY' })] $($p.title)"
        Write-Output "  $($p.url)  ($($p.headRefName))"
        Write-Output ("=" * 100)
        foreach ($f in $r.Files | Where-Object { $_.Todo.Count -or $_.Raw }) { Write-File $f }
        Write-Output ""
        Write-Output "  git commit -m `"upstream ghidra changes for pr #$($p.number)`""
    }
} finally {
    Pop-Location
    # A failed "git show" of a missing .func.hpp is expected and must not become the script's exit code
    $global:LASTEXITCODE = 0
}
