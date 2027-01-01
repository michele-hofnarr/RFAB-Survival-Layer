#include "PCH.h"

#include "Core/Player.h"

#include "Core/Forms.h"

#include <algorithm>

namespace RSL
{
    RE::PlayerCharacter* Player()
    {
        return RE::PlayerCharacter::GetSingleton();
    }

    float PlayerAV(RE::ActorValue a_value)
    {
        auto* player = Player();
        // Through AsActorValueOwner by name: PlayerCharacter inherits the
        // interface more than once and the call is ambiguous without saying
        // which.
        auto* owner = player ? player->AsActorValueOwner() : nullptr;
        return owner ? owner->GetActorValue(a_value) : 0.0f;
    }

    float PlayerBaseAV(RE::ActorValue a_value)
    {
        auto* player = Player();
        auto* owner = player ? player->AsActorValueOwner() : nullptr;
        return owner ? owner->GetPermanentActorValue(a_value) : 0.0f;
    }

    float DiseaseResist()
    {
        const float resist = PlayerAV(RE::ActorValue::kResistDisease);

        auto* player = Player();
        auto* target = player ? player->AsMagicTarget() : nullptr;
        auto* effects = target ? target->GetActiveEffectList() : nullptr;
        if (!Forms::mgefDiseaseImmunity || !effects) {
            return resist;
        }
        for (const auto* active : *effects) {
            if (active && active->GetBaseObject() == Forms::mgefDiseaseImmunity &&
                EffectWorking(*active)) {
                return std::max(resist, 100.0f);
            }
        }
        return resist;
    }

    bool EffectWorking(const RE::ActiveEffect& a_effect)
    {
        using Flag = RE::ActiveEffect::Flag;
        return !a_effect.flags.any(Flag::kInactive, Flag::kDispelled) &&
               a_effect.conditionStatus != RE::ActiveEffect::ConditionStatus::kFalse;
    }
}
