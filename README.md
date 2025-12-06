# Expansion Quests Addon

An extension mod for DayZ Expansion Quests that allows you to create quests where players can collect any combination of items to complete the objective.

## What This Mod Does

This mod adds a new feature to Expansion Quests called **"Any Collection Amount"**. 

**Normal Collection Quest (without this mod):**
- "Collect 10 Carp OR 10 Mackerel" - You must collect all of one type

**With This Mod:**
- "Collect 10 fish total (any combination)" - You can mix and match:
  - 5 Carp + 5 Mackerel ✅
  - 10 Carp + 0 Mackerel ✅
  - 3 Carp + 7 Mackerel ✅
  - Any combination that adds up to 10!

## Features

- ✅ Collect any combination of items to reach the total needed
- ✅ Correctly counts stacked items (5 items in one stack = 5 items)
- ✅ Smart filtering (won't use decayed items or items from other quests)
- ✅ Reward items can be sold/traded (when configured correctly)
- ✅ Shows accurate progress in the quest menu

## Requirements

- DayZ Server
- DayZ Expansion Bundle (DayZ Expansion Quests mod)

## Installation

1. Download the mod
2. Place it in your server's mod folder
3. Add `Expansion_Quests_Addon` to your server's mod list
4. Make sure `DayZExpansion_Quests_Scripts` loads before this mod

## How to Create an "Any Collection" Quest

### Step 1: Create the Objective File

Create a file in your server's quest objectives folder: `profiles/ExpansionMod/Quests/Objectives/Collection/`

**Example: `COL_ID101_Trophy_Pond_Challenge.json`**

```json
{
  "ConfigVersion": 28,
  "ID": 101,
  "ObjectiveType": 4,
  "ObjectiveText": "Catch 10 Trophy Pond Fish",
  "TimeLimit": -1,
  "Active": 1,
  "AnyCollectionsAmount": 10,
  "Collections": [
    {
      "Amount": 10,
      "ClassName": "Carp",
      "QuantityPercent": -1,
      "MinQuantityPercent": -1
    },
    {
      "Amount": 10,
      "ClassName": "Mackerel",
      "QuantityPercent": -1,
      "MinQuantityPercent": -1
    }
  ],
  "MaxDistance": 0.0,
  "MarkerName": "",
  "ShowDistance": 1,
  "AddItemsToNearbyMarketZone": 0,
  "NeedAnyCollection": 1
}
```

**What You Need to Set:**
- `AnyCollectionsAmount`: The total number of items needed (e.g., `10`)
- `NeedAnyCollection`: Must be `1`
- `Collections`: List the item types players can collect
  - `ClassName`: The item name (e.g., "Carp", "Mackerel")
  - `Amount`: Set this to match or be higher than `AnyCollectionsAmount`

### Step 2: Create the Quest File

Create a quest file in: `profiles/ExpansionMod/Quests/Quests/`

**Example: `COL_ID101_Trophy_Pond_Challenge.json`**

```json
{
  "ConfigVersion": 22,
  "ID": 101,
  "Type": 1,
  "Title": "Trophy Pond Challenge",
  "ObjectiveText": "Catch a trophy fish from the pond",
  "Active": 1,
  "Repeatable": 1,
  "Rewards": [
    {
      "ClassName": "CJ_Goldbar",
      "Amount": 5,
      "QuestID": -1,
      "Chance": 0.0
    }
  ],
  "Objectives": [
    {
      "ConfigVersion": 28,
      "ID": 101,
      "ObjectiveType": 4
    }
  ]
}
```

**Important:** Set `QuestID: -1` in rewards so players can sell/trade them!

## Example Quest: Collect Any 10 Fish

**What Players See:**
- Objective: "Catch 10 Trophy Pond Fish"
- They can collect any combination: Carp, Mackerel, or both
- Progress shows: "5/10 Carp" and "5/10 Mackerel" (or whatever they have)

**What Happens:**
- Player collects 5 Carp + 5 Mackerel = 10 total ✅ Quest Complete!
- Player collects 10 Carp = 10 total ✅ Quest Complete!
- Player collects 3 Carp + 7 Mackerel = 10 total ✅ Quest Complete!

## Configuration Tips

### Making Reward Items Sellable

To let players sell/trade reward items, set `QuestID: -1`:

```json
{
  "ClassName": "CJ_Goldbar",
  "Amount": 5,
  "QuestID": -1
}
```

### Stacked Items

The mod handles stacked items correctly:
- If you have 5 Carp in one stack, it counts as 5 items
- If you need 10 and have 12, it removes 10 and leaves 2

## Troubleshooting

**Quest won't complete?**
- Make sure `NeedAnyCollection: 1` is set
- Make sure `AnyCollectionsAmount` is greater than 0
- Check that item names are correct

**Items not being removed?**
- Check server logs for errors
- Make sure items are in player inventory
- Items that are decayed/rotten won't be used

**Reward items marked as quest items?**
- Set `QuestID: -1` in the reward config (not `0`)

## Version

Current Version: **1.1**

## Compatibility

- DayZ Expansion Quests: Latest version
- DayZ: 1.28+
- Tested with Expansion Quest system updates (December 2025)

## Support

If you encounter issues, check your server logs for error messages related to quest turn-in or completion.
