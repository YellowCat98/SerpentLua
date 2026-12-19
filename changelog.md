# Changelog

## 2.1.0
- Scripts: Scripts can now use `bit`.
- SL Plugin: Now following the same version as SerpentLua.

## 2.0.0
- Lua: Switched to LuaJIT 2.1

- Platform: Added 2.2091 support for Windows, Android, and iOS (macOS support is coming later!)

- Plugin Index: Removed plugin index due to native plugins being removed.

- Internal: Removed `ScriptMetadata::plugins` and renamed `ScriptMetadata::pluginsNEW` to `ScriptMetadata::plugins`
- Internal: Reorganized code. (boy do i have to reorganize code a lot!)
- Internal: Removed all usage of `std::filesystem::path` and replaced it with `asp::fs`.

- SL Plugin v2.0.0: Changed `SL.ScriptMetadata.plugins`'s type from an array to a table. (view examples)
- SL Plugin v2.0.0: Removed `SL.playground.init`, no need to call it now.
- SL Plugin v2.0.0: Removed `SL.ScriptMetadata.errors`.
- SL Plugin v2.0.0: Added a way to modify layers through their IDs. Read SL Example 04 in the GitHub repository for documentation.

- Plugins: Discontinued native plugins.
- Plugins: Do not unload unused plugins so mod developers can assume their plugin is alive after it's initialized.
- Plugins: Removed `PluginMetadata` and placed its contents in `Plugin`.
- Plugins: Removed all metadata keys except `name`, `id`, and `version`.

- Scripts: removed `--@nostd` metadata flag.

- API changes: added `PluginMetadata` and `ScriptMetadata` getter functions and made the variables private. (`getName`, `getID`, etc.)
- API changes: Removed `PluginMetadata::loaded`, `ScriptMetadata::loaded`, `ScriptMetadata::nostd`.
- API changes: Replaced plugin API with an easier to understand optional API (read README in GitHub for documentation!)

- Misc: Rewritten open scripts button in the settings menu to use Geode's official tools. (the old implementation WAS working but it broke in geode v6 probably due to breaking changes and it cost less to just rewrite it)

- License: Switched to using Boost Software License v1.0 due to GNU General Public License v3.0 being too restricting.

## 1.7.0
- Script Metadata: Reorganize code.
- Script Metadata: New syntax for `plugins` key that describes what version your plugin targets. (read the README in the GitHub repository for details)
- Internal: Fix Semantic Versioning comparing issue. (If SL v1.8.0 ever gets released, scripts written for it won't work on v1.7.0)
- Error logging: Clearer errors (that you probably won't see unless you have two bits of RAM)

## 1.6.0
- SL Plugin v1.4.0: Add new `fmt` table.
- SL Plugin v1.4.0: Reorganized code.

## 1.5.0
- SL Plugin v1.3.0: Add new `Notification` node type.

## 1.4.0
- Internal: Reorganize code.
- UI: Add a "never show again" option in the `lua.dll` popup.
- UI: Added new select UI for plugins and scripts.
- UI: Removed plugin/script button in scripts/plugins UI.
- UI: Unnoticeably faster plugin/script lookup.
- Settings: New setting for the plugin index server URL and a setting to authenticate with Argon on startup.
- Plugins: Installs plugin via ID.
- Server: UI Utilities for SL Index Staff and SL Plugin Developers.
- Script termination: Log error properly (how did it take me this long to find this)
- SL Plugin v1.2.1: Fixed issue with createFromCCNode not allowing calling non-Node exclusive methods when type is provided.
- Error handling: Made lua panic popup more detailed.
- Native Plugins: Add deprecation warning for dynamic libraries.
- Metadata: Fixed description grammar and removed `offline` tag.
- Minecraft: Removed Herobrine.

Dev note #1: "I hate layouts"-me

## 1.3.0
- SL Plugin v1.2.0: Add new `Alert` node type.

## 1.2.1
- SL Plugin v1.1.1: Basic code improvements.
- UI: Allow multiple scripts/plugins of the same name to appear in the UI.

## 1.2.0
- SL Plugin v1.1.0: Added new `enums` table.
- SL Plugin v1.1.0: Added basic UI utilities.
- Error handling: Show system-level alert on lua panic (used to previously print error and exit immediately)

## 1.1.0
- API: Expose `ScriptMetadata::getScriptByState`.
- API: Expose `ScriptMetadata::getScriptByID`.
- UI: Alphabetically sort scripts and plugins by name. (serpentlua std is always on top btw)

## 1.0.2
- Internal: Compare versions while taking Semantic Versioning into account.
- Script/Plugin metadata: Allow leading `v` in version.
- Script/Plugin metadata: Error check version.
- UI: Always have a leading `v` in version regardless of whether the version has one or not.

## 1.0.1
- Internal: Properly handle error for `createDirectory` functions.

## 1.0.0
- Internal: use Geode's `pathToString` utility and remove useless `.string()` calls.

## 1.0.0-alpha.2
- UI: Make missing lua.dll popup better.
- UI: Plugins that were never used show up in Plugins list.
- UI: Add plugin indicator.
- UI: Add delete script/plugin buttons.
- UI: Add restart required indicator.
- API: Add `native` key to `PluginMetadata`.
- API: Add `path` key to `PluginMetadata`.
- Plugin: Separate `serpentlua.std` plugin version from SerpentLua version.

## 1.0.0-alpha.1
- Initial release