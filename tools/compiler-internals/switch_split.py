"""Model of how c2 lowers a `switch` (speed build): which parts become jump tables and where it splits.

usage: switch_split.py GROUP [GROUP ...]

A GROUP is one case group as c2 sees it after SwTidyCases (0x10bedb20): a value `66` or a run of consecutive
values that share one case body `160-171`. Two runs with *identical but separately written* bodies are two
groups, also when they are adjacent (`313-317 318-322`): the bodies are merged only later, by the tail merge.
Cases whose body is just `break` do not count, they are dropped as the default.

Prints the decision tree: T(lo..hi) a jump table, L(...) a compare chain, [left | Ppivot | right] a split with
`cmp pivot; jg right; je pivot` (`cmp hi; jg; cmp lo; jge` for a run).

    python switch_split.py 66 160-171 175 176-177 190-194 301-308 310-311 313-322 324-328 330 358
    [L(66) | P160-171 | T(175..358)]
    python switch_split.py 66 160-165 166-171 175 176-177 190-194 301-308 310-311 313-317 318-322 324 325-328 330 358
    [[T(66..177) | P190-194 | T(301..322)] | P324 | T(325..358)]

The rules (SwChooseMethod 0x10bed470, SwSelectType 0x10beda70, SwJumpTableSplit 0x10beea00, parameters at
0x10cd97c0: 4, 4, 3, 255):

- compares = groups, a run counting 2. Fewer than 4: compare chain.
- range (last hi - first lo) below 255, or at most 4 x compares: one jump table.
- otherwise split. Groups are clustered by their low values (a cluster grows while 3 x its size covers its
  range); a cluster then swallows the following clusters that end within 254 of its start if together they hold
  more than 9 groups. With fewer than two clusters, or no cluster of 4 groups, the pivot is the middle group
  (index n / 2). Otherwise the pivot is the group right after the first cluster if that has 4 groups or more, else
  the group after the clusters that fit in the first half.
- both sides are lowered the same way.

So the *number of groups* on each side moves the pivot, and identical bodies written as separate groups change
the tree without changing the final code of the bodies (TriggerPlaceBuildingCommand 0x004451C0).
"""

import sys

GAP, MIN_TABLE, TABLE_RANGE = 3, 4, 0xff


def split(nodes):
    """SwJumpTableSplit: 1-based position of the pivot, or len + 1 for 'the middle'."""
    count = len(nodes)
    clusters = []
    current = [nodes[0][0], nodes[0][0], 1]
    previous = nodes[0][0]
    index = 0
    remaining = count
    while True:
        remaining -= 1
        if remaining == 0:
            current[1] = previous
            clusters.append(current)
            break
        index += 1
        low = nodes[index][0]
        if (low - previous > GAP and remaining != 1 and 2 * low - previous <= nodes[index + 1][0]) \
                or current[2] * GAP < low - current[0] + 1:
            current[1] = previous
            clusters.append(current)
            current = [low, low, 1]
            previous = low
            if len(clusters) == 0x6e:
                break
            continue
        previous = low
        current[2] += 1
    index = 0
    while index < len(clusters):
        total = 0
        taken = 0
        for other in clusters[index + 1:]:
            if other[1] - clusters[index][0] > TABLE_RANGE - 1:
                break
            total += other[2]
            taken += 1
        if total + clusters[index][2] > 9 and taken:
            clusters[index] = [clusters[index][0], clusters[index + taken][1], total + clusters[index][2]]
            del clusters[index + 1:index + taken + 1]
        index += 1
    if len(clusters) < 2 or max(cluster[2] for cluster in clusters) < MIN_TABLE:
        return count + 1
    if clusters[0][2] >= MIN_TABLE:
        return clusters[0][2] + 1
    total = 0
    index = 0
    for cluster in clusters:
        if count // 2 < total + cluster[2]:
            break
        total += cluster[2]
        index += 1
    return (total if total else clusters[index][2]) + 1


def name(node):
    return '%d' % node[0] if node[0] == node[1] else '%d-%d' % node


def choose(nodes):
    """SwChooseMethod: the tree as text."""
    if not nodes:
        return ''
    compares = sum(1 if low == high else 2 for low, high in nodes)
    if compares < MIN_TABLE:
        return 'L(%s)' % ','.join(name(node) for node in nodes)
    value_range = nodes[-1][1] - nodes[0][0]
    if value_range < TABLE_RANGE or value_range <= compares * 4:
        return 'T(%d..%d)' % (nodes[0][0], nodes[-1][1])
    index = split(nodes) - 1
    if index == len(nodes):
        index = len(nodes) // 2
    return '[%s | P%s | %s]' % (choose(nodes[:index]), name(nodes[index]), choose(nodes[index + 1:]))


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    nodes = []
    for argument in sys.argv[1:]:
        low, _, high = argument.partition('-')
        nodes.append((int(low, 0), int(high or low, 0)))
    print(choose(sorted(nodes)))


if __name__ == '__main__':
    main()
