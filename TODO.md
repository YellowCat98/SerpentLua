# TODO

- The top most unchecked todos are for the next SerpentLua update, the ones at the very bottom are unplanned for future updates.
- Just because everything in the latest update is crossed out doesn't mean that the update is finished. Updates still need testing and certain bugs are still present.

## 2.0.0:
- ~~Plugins: Stop supporting dynamic linking.~~ ✓
- ~~Lua: Use LuaJIT.~~ ✓
- ~~Plugins: Rebuild plugins to be a .zip file (keeps the .slp extension though) and use a lua file as an entry point. (While the developer can make the actual plugin a DLL loaded by the lua script via FFI. Metadata will be provided in the plugin script entry like scripts.)~~ (removed all native plugins anyway)
- ~~Remove `ScriptMetadata::plugins` and rename `ScriptMetadata::pluginsNEW` to `ScriptMetadata::plugins`.~~ ✓
- ~~Force target plugin version specification.~~ ✓
- Fix issue where a mod that uses SerpentLua as a dependency causes plugins to not load when it's disabled.

## 1.4.0
- ~~Plugins: Plugin repository.~~ ✓

## 1.3.0
- ~~SL Plugin (1.2.0): Add FLAlertLayer utilities.~~ ✓

## 1.2.0
- ~~SL Plugin (1.1.0): Basic UI utilities.~~ ✓
- ~~UI: Add ID to SerpentLua button.~~ ✓

## 1.1.0
- ~~ScriptMetadata (1.1.0): Add a `getFromState` function to ScriptMetadata.~~ ✓
- ~~UI (1.0.0): Alphabetically list scripts/plugins by name.~~ ✓

## 1.0.2
- ~~version stuff idk (1.0.2): Follow semver.~~ ✓

## 1.0.0
- ~~Native Plugin API (1.0.0): Access script metadata through ID and state~~ ✓
- ~~RuntimeManager (1.0.0): Add RuntimeManager::getFromState to retrieve metadata through lua_State* alone.~~ ✓

## 1.0.0-alpha.2
- ~~SerpentLua Standard (1.0.0-alpha.2): Make plugin metadata accessible for scripts.~~ ✓
- ~~SerpentLua Geode API: Add a createFromMod(Mod* mod) function to PluginMetadata.~~ ✓
- ~~SerpentLua Standard: Set Version in metadata with NonVString.~~ ✓
- ~~SerpentLua Script/Plugin Loading: Make the mod wait until every plugin has finished loading.~~ ✓
- ~~README: Finish the README~~ ✓
- ~~README: Document dynamic plugin dependencies.~~ ✓
- ~~SerpentLua: Remove useless includes in `main.cpp`~~ ✓
- ~~Scripts UI (1.0.0-alpha.2): Delete script button~~ ✓
- ~~Plugins UI (1.0.0-alpha.2): Visual Indicator between native plugins and non-native plugins.~~ ✓
- ~~Plugins UI (1.0.0-alpha.2): Keep Unloaded plugins' PluginMetadata in order to display them in Plugins UI.~~
- ~~UI (1.0.0-alpha.2): Make missing lua.dll popup #Better.~~ ✓
- ~~UI (1.0.0-alpha.2): Add an indicator when changes have been made~~ ✓

## idk
- UI: Add a UI for scripts, ideally the ability to view their contents in-game!