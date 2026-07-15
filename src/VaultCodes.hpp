#pragma once

#include <Geode/Geode.hpp>
#include <string_view>

// Identifies which vault we're currently looking at. Kept separate from the
// robtop class names so the popup logic is not tightly coupled to the hooks.
enum class VaultKind {
    TheVault,        // SecretLayer  — "The Vault"           (Scratch)
    VaultOfSecrets,  // SecretLayer2 — "Vault of Secrets"    (The Keeper)
    ChamberOfTime,   // SecretLayer3 — "Chamber of Time"     (The Keymaster)
    WraithVault,     // SecretLayer4 — "Vault of the Dead"   (2.2 Wraith)
    ChestRoom,       // SecretRewardsLayer — no codes, just chests
};

namespace vaultcodes {
    // Show the info popup for the given vault. Safe to call from a menu callback.
    void showInfoPopup(VaultKind kind);

    // Add the little (i) button to a vault layer. The layer is any CCNode
    // that already lives in the scene when init() has finished.
    void injectInfoButton(cocos2d::CCNode* layer, VaultKind kind);
}
