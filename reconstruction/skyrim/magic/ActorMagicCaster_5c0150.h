// Source exposure: mixed (community headers; sibling sources; CrashLogger PDB names; the pinned image listing and its run-time type information).
// Code origin: declarations follow CommonLibSSE-NG and the merged units, checked against the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14113b090.cpp:94 resembles EffectArchetypes::IsFlagSet (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140c50000_4_o2.cpp:1732 resembles CastingFlags::Test (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// ActorMagicCaster, ActorMagicCaster::CheckCast, a_spell, a_dualCast, a_effectStrength, a_reason, a_useBaseValueForCost, ActorMagicCaster::actor, castingSource, ActorMagicCaster::flags, kSkipCheckCast: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial view
// MagicSystem, CannotCastReason, kOK, kPowerUsed, kMultipleCast, kCastWhileShouting, kShoutWhileCasting, kShoutWhileRecovering, SpellType, kSpell, kPower, kLesserPower, kPoison, kEnchantment, kPotion, kIngredient, kVoicePower, kStaffEnchantment, kScroll, CastingType, kConstantEffect, kConcentration, Delivery, kSelf, ActorValue, kNone, kAlchemy: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); only the values used here
// kUnk01, kUnk04, kCharging: COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); values of MagicCaster::State there
// MagicState: GUESS(low); this unit's name for that enumeration
// EffectSetting, archetype, delivery, Effect, Effect::baseEffect, MagicItem, effects, GetSpellType, GetCastingType, IsFood, MagicTarget, SpellItem, ActorValueOwner, GetActorValue, GetPermanentActorValue, GetBaseActorValue, Actor, PlayerCharacter: STANDIN COMMUNITY(CharmedBaryon/CommonLibSSE-NG@b93280e, MIT); partial views with what the function uses
// MagicUtilities, UsesResourceOnRelease, MagicFormulas, CalcDualCastCost, CastingFlags, CastingFlags::bits, CastingFlags::Test: SIBLING(momusdigital/f4_decomp@ac7151ed, CC0-1.0); as in the merged skyrim/magic/ActorMagicCaster_5bfdd0.h and ActorMagicCaster_5c08e0.h
// PlayerCharacter::CheckCast_1406A2060: CRASHLOGGER_PDB(59818@2026.10.24)
// MagicItem::Unk54, MagicItem::Unk56, MagicItem::Unk57, MagicItem::Unk58, MagicItem::Unk59, MagicItem::Unk5A, MagicItem::Unk5B, MagicItem::Unk5C: GUESS(low)
// SpellItem::Function5d53a0, MagicItem::Function5d5250: GUESS(low)
// CalculateCost, GetCostActorValue, Function6d9340, IsInCastPowerList, GetVoiceRecoveryTime, g_actor31df300, g_player3230778, Function74a4d0, Function6d6820, CheckCast_1406A2060, Function5d0be0, Obj421fb0: the names the merged units give these callees and globals, labelled there
// ArchetypeInfo2076028, g_archetypeInfo2076028, ArchetypeInfo2076028::flags, EffectArchetypes, IsFlagSet, kOneCastFlag, kHandSourceBits, kOtherSourceBit, unk*, Unk*: GUESS(low); the archetype table as in the merged skyrim/magic/ActiveEffect_5bd8f0.h
#pragma once

#include <cstddef>
#include <cstdint>

#include "MagicCaster_5c08e0.h"
#include "../../skyrim_shared/forms/TESBoundObject_2ffd70.h"
#include "../../unmapped/support/Obj421fb0.h"

namespace MagicSystem
{
    enum class CannotCastReason
    {
        kOK = 0,
        kPowerUsed = 2,
        kMultipleCast = 4,
        kCastWhileShouting = 6,
        kShoutWhileCasting = 7,
        kShoutWhileRecovering = 8
    };

    enum class SpellType : std::int32_t
    {
        kSpell = 0,
        kPower = 2,
        kLesserPower = 3,
        kPoison = 5,
        kEnchantment = 6,
        kPotion = 7,
        kIngredient = 8,
        kVoicePower = 11,
        kStaffEnchantment = 12,
        kScroll = 13
    };

    enum class CastingType : std::int32_t
    {
        kConstantEffect = 0,
        kConcentration = 2
    };

    enum class Delivery : std::int32_t
    {
        kSelf = 0
    };
}

// The stages of a cast that the check tells apart; kept in MagicCaster::state.
enum class MagicState : std::int32_t
{
    kNone = 0,
    kUnk01 = 1,
    kUnk04 = 4,
    kCharging = 5
};

enum class ActorValue : std::int32_t
{
    kNone = -1,
    kAlchemy = 16
};

// What a magic effect does. Partial view: the archetype and the delivery.
class EffectSetting : public TESForm
{
public:
    std::uint8_t          unk020[0xA0];  // 020
    std::uint32_t         archetype;     // 0C0
    std::uint8_t          unk0C4[0x18];  // 0C4
    MagicSystem::Delivery delivery;      // 0DC
};
static_assert(offsetof(EffectSetting, archetype) == 0xC0, "EffectSetting::archetype offset");
static_assert(offsetof(EffectSetting, delivery) == 0xDC, "EffectSetting::delivery offset");

// One effect of a spell.
struct Effect
{
    std::uint8_t   unk00[0x10];  // 00
    EffectSetting* baseEffect;   // 10
};

// Fixed properties of one effect archetype.
struct ArchetypeInfo2076028
{
    std::uint32_t flags;     // 00
    std::uint32_t unk04[5];  // 04
};
static_assert(sizeof(ArchetypeInfo2076028) == 0x18, "ArchetypeInfo2076028 size");
extern const ArchetypeInfo2076028 g_archetypeInfo2076028[];  // data at 0x2076028

namespace EffectArchetypes
{
    // Tells whether an archetype has the flag with the given bit number.
    inline bool IsFlagSet(std::uint32_t a_archetype, std::uint32_t a_flagIndex)
    {
        return ((g_archetypeInfo2076028[a_archetype].flags >> a_flagIndex) & 1) != 0;
    }
}

// A spell, enchantment, ingredient or scroll. Partial view.
class MagicItem :
    public TESBoundObject,  // 00
    public TESFullName,     // 30
    public BGSKeywordForm   // 40
{
public:
    virtual MagicSystem::SpellType GetSpellType() const = 0;  // 53
    virtual void Unk54();  // 54
    virtual MagicSystem::CastingType GetCastingType() const = 0;  // 55
    virtual void Unk56();  // 56
    virtual void Unk57();  // 57
    virtual void Unk58();  // 58
    virtual void Unk59();  // 59
    virtual void Unk5A();  // 5A
    virtual void Unk5B();  // 5B
    virtual void Unk5C();  // 5C
    virtual bool IsFood() const;  // 5D

    float                         CalculateCost(Actor* a_caster) const;                              // callee at 0x151780
    ActorValue                    GetCostActorValue(MagicSystem::CastingSource a_source) const;      // callee at 0x5d51c0
    MagicSystem::CannotCastReason Function5d5250(MagicSystem::CastingSource a_source) const;          // callee at 0x5d5250

    BSTArray<Effect*> effects;  // 58
};
static_assert(offsetof(MagicItem, effects) == 0x58, "MagicItem::effects offset");

// A spell; only the one question asked of it here.
class SpellItem
{
public:
    static bool Function5d53a0(MagicItem* a_item, std::uint32_t a_source);  // callee at 0x5d53a0
};

// Something that magic can act on. Partial view.
class MagicTarget
{
public:
    virtual ~MagicTarget();  // 00

    std::uint8_t unk08[0x10];  // 08
};

// Something with health, magicka and other values. Partial view.
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();                                    // 00
    virtual float GetActorValue(ActorValue a_akValue);             // 01
    virtual float GetPermanentActorValue(ActorValue a_akValue);    // 02
    virtual float GetBaseActorValue(ActorValue a_akValue);         // 03
};

// A person or creature in the world. Partial view.
class Actor :
    public TESObjectREFR,   // 00
    public MagicTarget,     // A0
    public ActorValueOwner  // B8
{
public:
    float GetVoiceRecoveryTime() const;                  // callee at 0x6d92b0
    bool  IsInCastPowerList(MagicItem* a_power) const;   // callee at 0x6d5350
    bool  Function6d9340(MagicItem* a_spell);            // callee at 0x6d9340
};

extern Actor* g_actor31df300;  // data at 0x31df300, the player

// The player. Partial view.
class PlayerCharacter : public Actor
{
public:
    static std::uint8_t Function74a4d0();  // callee at 0x74a4d0
    std::uint8_t        Function6d6820();  // callee at 0x6d6820
    bool CheckCast_1406A2060(MagicItem* a_spell, Effect* a_effect, MagicSystem::CannotCastReason& a_reason);  // callee at 0x749510
};

extern PlayerCharacter* g_player3230778;  // data at 0x3230778

// guess: runs the check that an effect of the spell has for its caster
bool Function5d0be0(MagicCaster* a_caster, MagicItem* a_spell, Effect* a_effect, MagicSystem::CannotCastReason* a_reason);  // callee at 0x5d0be0

namespace MagicUtilities
{
    bool UsesResourceOnRelease(MagicItem* a_item, MagicSystem::CastingSource a_source);  // callee at 0x5d5420
}

namespace MagicFormulas
{
    float CalcDualCastCost(ActorValueOwner* a_caster, float a_cost);  // callee at 0x4221c0
}

// The state bits of an actor caster.
struct CastingFlags
{
    // Tells whether one of the flag bits is set.
    bool Test(std::uint32_t a_bit) const { return ((bits >> a_bit) & 1) != 0; }

    std::uint32_t bits;  // 00
};

// The caster of an actor's hand or voice. Partial view.
class ActorMagicCaster : public MagicCaster
{
public:
    bool CheckCast(MagicItem* a_spell, bool a_dualCast, float* a_effectStrength, MagicSystem::CannotCastReason* a_reason, bool a_useBaseValueForCost) override;  // 0A

    static constexpr std::uint32_t kSkipCheckCast = 1;   // bit number in the flags
    static constexpr std::uint32_t kOneCastFlag = 5;     // bit number in the archetype flags
    static constexpr std::uint8_t  kHandSourceBits = 3;  // left and right hand in the mask of busy casters
    static constexpr std::uint8_t  kOtherSourceBit = 4;  // the shout caster in that mask

    std::uint8_t               unk48[0x70];    // 48
    Actor*                     actor;          // B8
    std::uint8_t               unkC0[0x34];    // C0
    MagicSystem::CastingSource castingSource;  // F4
    CastingFlags               flags;          // F8
};
static_assert(offsetof(ActorMagicCaster, actor) == 0xB8, "ActorMagicCaster::actor offset");
static_assert(offsetof(ActorMagicCaster, flags) == 0xF8, "ActorMagicCaster::flags offset");
