#pragma once
#include "../name_exchange_rules.hpp"
#include <array>
#include <charconv>
#include <optional>
#include <string>
#include <string_view>

namespace qcodex::asset_readers::ff25::native {
    // Shared mechanical vocabulary; never accept a spelling without checking
    // the complete native FNV identity. This applies to models and clips alike.
    inline std::optional<std::string> known_bone_name(std::string_view identifier) {
        if (identifier.starts_with("0x") || identifier.starts_with("0X")) identifier.remove_prefix(2);
        std::uint64_t key = 0;
        const auto parsed = std::from_chars(identifier.data(), identifier.data() + identifier.size(), key, 16);
        if (parsed.ec != std::errc{} || parsed.ptr != identifier.data() + identifier.size()) return {};
        constexpr std::array words = {
            "j_bolt", "j_bolt_upper", "j_bolt_lower", "j_charginghandle", "j_charginghandle_arm",
            "j_follower", "j_mag_follower", "j_mag1_follower", "j_mag2_follower",
            "j_winder", "j_mag_winder", "j_mag1_winder", "j_mag2_winder"};
        for (const auto *name : words)
            if (name_exchange::bone_hash(name) == key) return std::string(name);
        return {};
    }
}
