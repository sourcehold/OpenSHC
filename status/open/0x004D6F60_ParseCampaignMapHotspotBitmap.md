# ParseCampaignMapHotspotBitmap (0x004D6F60)

- Score: **97.6%**
- Source: `src/OpenSHC/UI/MenuItems/Unknown27CampaignUnk/ParseCampaignMapHotspotBitmap.cpp`

## Status line

Instructions and registers match (quick_diff 1.0, 211/211). Left: two stack slots swapped (the file handle's home and the row start pointer), and the two loop end addresses resolve to other symbols

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/Unknown27CampaignUnk/ParseCampaignMapHotspotBitmap.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/Unknown27CampaignUnk/ParseCampaignMapHotspotBitmap.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/MenuItems/Unknown27CampaignUnk/ParseCampaignMapHotspotBitmap.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
