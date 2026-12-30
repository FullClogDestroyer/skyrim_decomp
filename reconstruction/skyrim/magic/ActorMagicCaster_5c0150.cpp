// Source exposure: mixed (community headers; sibling sources; CrashLogger PDB names; the pinned image listing).
// Code origin: original reconstruction from the pinned image listing.
// SPDX-License-Identifier: MIT (CommonLibSSE-NG declarations, Copyright (c) 2018 Ryan-rsm-McKenzie; full text: licenses/CommonLibSSE-NG.txt)
// Recipe: reconstruction/recipes/o2-fpfast.json
// 0x5c0150 ActorMagicCaster::CheckCast
// CI hash: 0x5c0150 ?CheckCast@ActorMagicCaster@@UEAA_NPEAVMagicItem@@_NPEAMPEAW4CannotCastReason@MagicSystem@@1@Z
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4global/f4g_14113b090.cpp:94 resembles EffectArchetypes::IsFlagSet (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Sibling source: momusdigital/f4_decomp@ac7151ed src/f4staging/f4blk_140c50000_4_o2.cpp:1732 resembles CastingFlags::Test (found by the origin check; not opened; nothing was adapted from it; CC0-1.0)
// Adapted bodies: none
#include "ActorMagicCaster_5c0150.h"

#include <cmath>

// Tells whether the caster may cast the spell now, and writes why not when a place for the reason is given.
// NOTE: original: stores through a_effectStrength without a test for an ingredient that is food.
// NOTE: the CrashLogger PDB names this function DialogueMenu::SetTransform; it is slot 0A of the ActorMagicCaster table.
bool ActorMagicCaster::CheckCast(MagicItem* a_spell, bool a_dualCast, float* a_effectStrength, MagicSystem::CannotCastReason* a_reason, bool a_useBaseValueForCost)
{
    bool result = true;
    if (!flags.Test(kSkipCheckCast)) {
        if (a_reason) {
            *a_reason = MagicSystem::CannotCastReason::kOK;
        }
        MagicItem* const spell = a_spell ? a_spell : currentSpell;
        if (spell) {
            const bool godMode = actor == g_actor31df300 && PlayerCharacter::Function74a4d0();
            if (!a_spell) {
                a_dualCast = GetIsDualCasting();
            }
            float cost = 0.0f;
            const ActorValue resource = spell->GetCostActorValue(castingSource);
            if (resource != ActorValue::kNone) {
                cost = spell->CalculateCost(actor);
                if (a_dualCast) {
                    cost = MagicFormulas::CalcDualCastCost(actor, cost);
                }
            }

            bool hasResource = true;
            bool recovering = false;
            if (!godMode) {
                recovering = fabsf(actor->GetVoiceRecoveryTime()) > 0.0001f && spell->GetSpellType() == MagicSystem::SpellType::kVoicePower;
                bool needsResource = false;
                switch (static_cast<MagicState>(state)) {
                case MagicState::kNone:
                case MagicState::kUnk01:
                    needsResource = resource != ActorValue::kNone;
                    break;
                case MagicState::kUnk04:
                    needsResource = SpellItem::Function5d53a0(spell, static_cast<std::uint32_t>(castingSource));
                    break;
                case MagicState::kCharging:
                    needsResource = MagicUtilities::UsesResourceOnRelease(spell, castingSource);
                    break;
                }
                if (needsResource && resource != ActorValue::kNone && cost != 0.0f) {
                    const float value = a_useBaseValueForCost ? actor->GetBaseActorValue(resource) : actor->GetActorValue(resource);
                    if (spell->GetCastingType() == MagicSystem::CastingType::kConcentration) {
                        hasResource = value > 0.0f;
                    } else {
                        hasResource = value >= cost;
                    }
                }
            }

            // A constant enchantment has no effects to check.
            const MagicItem* const enchantment = spell->GetSpellType() == MagicSystem::SpellType::kEnchantment ? spell : nullptr;
            const bool checkEffects = !enchantment || enchantment->GetCastingType() != MagicSystem::CastingType::kConstantEffect;
            bool multipleCast = false;
            bool castWhileShouting = false;
            bool failed = false;
            bool shoutWhileCasting = false;
            if (checkEffects) {
                MagicSystem::CannotCastReason effectReason = MagicSystem::CannotCastReason::kOK;
                for (std::uint32_t i = 0; i < spell->effects.size() && !multipleCast; ++i) {
                    Effect* const effect = spell->effects[i];
                    if (!Function5d0be0(this, spell, effect, &effectReason) ||
                        (actor == g_actor31df300 && !g_player3230778->CheckCast_1406A2060(spell, effect, effectReason))) {
                        failed = true;
                        if (a_reason) {
                            *a_reason = effectReason;
                        }
                        break;
                    }
                    if (effect) {
                        // one bit for each casting source that has a spell set
                        const std::uint8_t casting = static_cast<PlayerCharacter*>(actor)->Function6d6820();
                        if (effect->baseEffect->delivery == MagicSystem::Delivery::kSelf &&
                            EffectArchetypes::IsFlagSet(effect->baseEffect->archetype, kOneCastFlag)) {
                            const std::uint8_t others = casting & ~(1 << static_cast<std::int32_t>(castingSource));
                            multipleCast = others != 0;
                        }
                        castWhileShouting = (casting & kOtherSourceBit) != 0 &&
                            (castingSource == MagicSystem::CastingSource::kLeftHand || castingSource == MagicSystem::CastingSource::kRightHand);
                        shoutWhileCasting = (casting & kHandSourceBits) != 0 && castingSource == MagicSystem::CastingSource::kOther;
                    }
                }
            }

            if (a_reason) {
                if (recovering) {
                    *a_reason = MagicSystem::CannotCastReason::kShoutWhileRecovering;
                } else if (!hasResource) {
                    *a_reason = spell->Function5d5250(castingSource);
                } else if (multipleCast) {
                    *a_reason = MagicSystem::CannotCastReason::kMultipleCast;
                } else if (castWhileShouting) {
                    *a_reason = MagicSystem::CannotCastReason::kCastWhileShouting;
                } else if (shoutWhileCasting) {
                    *a_reason = MagicSystem::CannotCastReason::kShoutWhileCasting;
                }
            }

            if (failed) {
                result = false;
            } else {
                switch (spell->GetSpellType()) {
                case MagicSystem::SpellType::kPower:
                    if (!godMode && actor->IsInCastPowerList(spell)) {
                        if (a_reason) {
                            *a_reason = MagicSystem::CannotCastReason::kPowerUsed;
                        }
                        result = false;
                        break;
                    }
                    // falls through
                case MagicSystem::SpellType::kLesserPower:
                    if (!godMode && actor->IsInCastPowerList(spell)) {
                        result = false;
                        break;
                    }
                    // falls through
                case MagicSystem::SpellType::kPoison:
                case MagicSystem::SpellType::kStaffEnchantment:
                    result = godMode || (hasResource && !multipleCast);
                    break;
                case MagicSystem::SpellType::kVoicePower:
                    result = godMode || !(recovering || multipleCast || shoutWhileCasting);
                    if (result && static_cast<MagicState>(state) == MagicState::kCharging && actor->Function6d9340(spell) &&
                        actor->IsInCastPowerList(spell)) {
                        if (a_reason) {
                            *a_reason = MagicSystem::CannotCastReason::kPowerUsed;
                        }
                        result = false;
                    }
                    break;
                case MagicSystem::SpellType::kSpell:
                    result = godMode || (hasResource && !multipleCast && !castWhileShouting);
                    break;
                case MagicSystem::SpellType::kScroll:
                    result = godMode || !(multipleCast || castWhileShouting);
                    break;
                case MagicSystem::SpellType::kEnchantment:
                case MagicSystem::SpellType::kPotion:
                    result = true;
                    break;
                case MagicSystem::SpellType::kIngredient:
                    // an ingredient can always be used; its strength is zero when it is food
                    if (spell->IsFood()) {
                        *a_effectStrength = 0.0f;
                    } else {
                        const float alchemy = actor->GetActorValue(ActorValue::kAlchemy);
                        if (a_effectStrength) {
                            *a_effectStrength = Obj421fb0::Function421fb0(alchemy);
                        }
                    }
                    result = true;
                    break;
                }
            }
        } else {
            result = false;
        }
    }
    return result;
}
