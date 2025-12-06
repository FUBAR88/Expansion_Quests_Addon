# Expansion Quests Addon - AnyCollection Support

## Overview
This addon extends the DayZ Expansion Quests Collection objective type (Type 4) by adding an `AnyCollectionsAmount` field. This allows quest designers to create objectives where players can collect any combination of items from a predefined list to reach a total amount, rather than requiring specific amounts of each item type.

## Features
- **Any Collection Amount Support**: Collect any X items total from multiple collection types
- **Stack Amount Handling**: Correctly counts stacked items (e.g., 5 Carp in one stack = 5 items)
- **Smart Item Filtering**: Only processes valid items (not decayed, not quest items from other quests)
- **Reward Item Fix**: Reward items with `QuestID: -1` won't be marked as quest items (can be sold/traded)
- **Menu Display**: Shows correct item counts in quest menu
- **Backward Compatibility**: Original collection objectives (Type 4) remain unchanged

## Configuration Format

### AnyCollection Objective JSON Structure

This mod extends the existing Collection objective type (Type 4) with an `AnyCollectionsAmount` field.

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

### Key Parameters
- **ObjectiveType**: Must be `4` (Collection objective type)
- **NeedAnyCollection**: Must be `1` (enables "any collection" mode from base Expansion Quest)
- **AnyCollectionsAmount**: Number of items required total (any combination from Collections)
- **Collections**: Array of item types that can be collected
  - Each entry has `Amount` (required by base system, but mod uses `AnyCollectionsAmount` instead)
  - `ClassName`: The item class name (e.g., "Carp", "Mackerel")

## How It Works

**Base Expansion Quest (without this mod):**
- With `NeedAnyCollection: 1`, you need to collect the `Amount` specified for **ONE** of the collection types
- Example: Carp `Amount: 10`, Mackerel `Amount: 10` → Need either 10 Carp **OR** 10 Mackerel

**With This Mod:**
- When `AnyCollectionsAmount` is set, you need to collect that **TOTAL** amount from **ANY combination**
- Example: `AnyCollectionsAmount: 10`, Carp `Amount: 10`, Mackerel `Amount: 10` → Need 10 total (5+5, 10+0, 3+7, etc.)

## Usage Examples

### Example 1: Fish Collection (Need 10 total)
```json
{
  "AnyCollectionsAmount": 10,
  "NeedAnyCollection": 1,
  "Collections": [
    {
      "Amount": 10,
      "ClassName": "Carp"
    },
    {
      "Amount": 10,
      "ClassName": "Mackerel"
    }
  ]
}
```
**Result:** Player can collect 5 Carp + 5 Mackerel, or 10 Carp, or any combination totaling 10.

### Example 2: Scavenger Hunt (Need 5 total from 3 types)
```json
{
  "AnyCollectionsAmount": 5,
  "NeedAnyCollection": 1,
  "Collections": [
    {
      "Amount": 5,
      "ClassName": "Apple"
    },
    {
      "Amount": 5,
      "ClassName": "Pear"
    },
    {
      "Amount": 5,
      "ClassName": "Banana"
    }
  ]
}
```
**Result:** Player can collect any combination: 3 Apple + 2 Pear, or 5 Apple, or 2+2+1, etc.

## Installation

1. Place the addon files in your DayZ server's mod directory
2. Add `Expansion_Quests_Addon` to your server's mod list
3. Ensure `DayZExpansion_Quests_Scripts` loads before this mod
4. Create objective files in `profiles/ExpansionMod/Quests/Objectives/Collection/`
5. Use ObjectiveType `4` with `NeedAnyCollection: 1` and `AnyCollectionsAmount` set

## Quest Integration

To use AnyCollection objectives in your quests:

1. Create a Collection objective file (ObjectiveType `4`)
2. Set `NeedAnyCollection: 1`
3. Set `AnyCollectionsAmount` to the required total number of items
4. Add items to `Collections` array (set `Amount` to match or exceed `AnyCollectionsAmount`)
5. Reference the objective in your quest JSON with the correct ID

## Benefits

- **Flexibility**: Players can choose which items to collect
- **Variety**: Reduces repetitive quest completion
- **Scalability**: Easy to add more items to collection lists
- **Player Choice**: Increases engagement and replayability
- **Backward Compatibility**: Doesn't affect existing collection quests

## Technical Notes

- The system tracks progress in real-time as items are added/removed from inventory
- Items are counted by stack amounts (5 items in one stack = 5 items counted)
- The objective completes when total collected items >= `AnyCollectionsAmount`
- Progress is displayed showing current count vs required amount for each item type
- All standard quest features (rewards, reputation, etc.) work normally
- Stacked items are handled correctly (partial stacks supported)

## Troubleshooting

- Ensure ObjectiveType is set to `4` (Collection type)
- Verify `NeedAnyCollection: 1` is set
- Verify `AnyCollectionsAmount` is greater than 0
- Check that item class names in Collections are valid DayZ items
- Make sure the objective file is in `profiles/ExpansionMod/Quests/Objectives/Collection/`
- For sellable rewards, set `QuestID: -1` in reward config
