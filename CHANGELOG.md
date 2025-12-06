# Changelog

All notable changes to the Expansion Quests Addon will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.1] - 2025-12-06

### Fixed
- Fixed item deletion logic to correctly remove items across all collection types (not per type)
- Fixed stack amount handling - now correctly counts stacked items using `Expansion_GetStackAmount()`
- Fixed reward items being marked as quest items - added support for `QuestID: -1` to prevent marking
- Fixed item filtering - now uses `CanAddItem()` to filter out invalid items (decayed, already quest items, etc.)
- Fixed `IsAnyCollectionObjective()` to check both `NeedAnyCollection()` AND `AnyCollectionsAmount > 0`
- Fixed menu display to show correct stack amounts instead of item counts

### Changed
- Improved item collection logic - collects all items first, then processes them together
- Improved item deletion - handles partial stacks correctly
- Updated to work with latest DayZ Expansion Quest system updates

### Added
- Added `CanAddItem()` filtering to prevent processing invalid items
- Added check to exclude items that are quest items for other quests
- Added reward item fix in `ExpansionQuestModded.c` to unmark items when `QuestID: -1`

### Removed
- Removed test files (`ExpansionQuestTestCompatibility.c`)
- Removed alternative implementation files (`ExpansionQuestAnyCollectionExtension_ALTERNATIVE.c`)
- Removed temporary documentation files

## [1.0] - 2025-09-06

### Added
- Initial release
- Support for "Any Collection" objectives with custom amounts
- Extended `ExpansionQuestObjectiveCollectionConfig` with `AnyCollectionsAmount` field
- Custom completion checking for any collection objectives
- Custom turn-in logic for any collection objectives
- Menu display updates for any collection quests

### Known Issues
- Items were counted by quantity, not stack amounts (fixed in 1.1)
- Item deletion logic removed items per collection type instead of total (fixed in 1.1)
- Reward items were marked as quest items (fixed in 1.1)

---

## Version History

- **1.1** (2025-12-06): Compatibility update for DayZ/Expansion Quest updates, bug fixes
- **1.0** (2025-09-06): Initial release

