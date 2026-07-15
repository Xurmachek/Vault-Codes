// ---------------------------------------------------------------------------
//  Hooks.cpp — исправленные хуки под сигнатуры Geometry Dash 2.2081
// ---------------------------------------------------------------------------

#include "VaultCodes.hpp"

#include <Geode/modify/SecretLayer.hpp>
#include <Geode/modify/SecretLayer2.hpp>
#include <Geode/modify/SecretLayer3.hpp>
#include <Geode/modify/SecretLayer4.hpp>

using namespace geode::prelude;

// The Vault — оригинальное хранилище 1.9 (Scratch)
struct $modify(VaultCodesTV, SecretLayer) {
    bool init() {
        if (!SecretLayer::init()) return false;
        vaultcodes::injectInfoButton(this, VaultKind::TheVault);
        return true;
    }
};

// Vault of Secrets — хранилище 2.1 (The Keeper)
struct $modify(VaultCodesVoS, SecretLayer2) {
    bool init() {
        if (!SecretLayer2::init()) return false;
        vaultcodes::injectInfoButton(this, VaultKind::VaultOfSecrets);
        return true;
    }
};

// Chamber of Time — Комната времени (Keymaster)
struct $modify(VaultCodesCoT, SecretLayer3) {
    bool init() {
        if (!SecretLayer3::init()) return false;
        vaultcodes::injectInfoButton(this, VaultKind::ChamberOfTime);
        return true;
    }
};

// Wraith / "Vault of the Dead" — Хранилище Призрака в Башне (2.2)
struct $modify(VaultCodesWraith, SecretLayer4) {
    bool init() {
        if (!SecretLayer4::init()) return false;
        vaultcodes::injectInfoButton(this, VaultKind::WraithVault);
        return true;
    }
};