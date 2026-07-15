# Vault Codes

Adds a small `(i)` icon to every vault screen in Geometry Dash 2.2081. Tapping
it shows a scrollable list of every publicly-known secret code for the vault
you're currently looking at.

Supported vaults:

| Class                | Vault                | Keeper       |
|----------------------|----------------------|--------------|
| `SecretLayer`        | The Vault            | Scratch      |
| `SecretLayer2`       | Vault of Secrets     | The Keeper   |
| `SecretLayer3`       | Chamber of Time      | Keymaster    |
| `SecretLayer4`       | Vault of the Dead    | Wraith (2.2) |
| `SecretRewardsLayer` | Chest / Reward room  | —            |

## How it works

* **Hooks** — `src/Hooks.cpp` uses `$modify` on each vault layer's `init()`
  and calls into `vaultcodes::injectInfoButton()` after the original init
  has succeeded.
* **Button** — `injectInfoButton()` builds a `CCMenu` with a
  `CCMenuItemSpriteExtra` using the stock `GJ_infoIcon_001.png` sprite.
  The menu is positioned at `winSize.width - 25, winSize.height - 25` so it
  scales with any aspect ratio. A high z-order (`1000`) keeps it above the
  keeper artwork.
* **Popup** — A `geode::Popup<VaultKind>` embeds a `ScrollLayer` containing a
  wrapped `chatFont.fnt` label. The vault kind picks which `CodeEntry` array
  gets rendered, so adding a new vault only means adding one hook and one
  table.
* **Spoiler toggle** — a `bool` setting in `mod.json` hides the code strings
  behind asterisks while still showing the reward description.

## Building

```bash
# Requires the Geode CLI and $GEODE_SDK env var.
geode build          # or: cmake -B build && cmake --build build
```

The resulting `.geode` file will land in `build/`.
