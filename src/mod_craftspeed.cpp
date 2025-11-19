#include "ScriptMgr.h"
#include "Player.h"
#include "SpellInfo.h"
#include "Spell.h"
#include "Config.h"
#include "Log.h"

/*
 * Module: Craft Speed Modifier
 *
 * Accelerates any crafting spell (SPELL_EFFECT_CREATE_ITEM) if reagent1 > 0.
 *
 * Controlled by:
 *   CraftSpeed.Multiplier (float) default = 0.50
 *
 * Example:
 *   CraftSpeed.Multiplier = 0.25 → Cast time becomes 25% of normal.
 */

class CraftSpeed_PlayerScript : public PlayerScript
{
public:
    CraftSpeed_PlayerScript() : PlayerScript("CraftSpeed_PlayerScript")
    {
        _multiplier = sConfigMgr->GetFloatDefault("CraftSpeed.Multiplier", 0.50f);

        LOG_INFO("module", "[CraftSpeed] Loaded. Multiplier: {}", _multiplier);
    }

    void OnBeforeCast(Player* player, Spell* spell, bool /*skipCheck*/) override
    {
        if (!player || !spell)
            return;

        SpellInfo const* info = spell->m_spellInfo;
        if (!info)
            return;

        // Only spells with a cast time
        if (info->CalcCastTime() <= 0)
            return;

        // Must have reagent1 > 0
        if (info->Reagent[0] <= 0)
            return;

        // Must have a CREATE_ITEM effect
        bool createsItem = false;
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        {
            if (info->Effects[i].Effect == SPELL_EFFECT_CREATE_ITEM)
            {
                createsItem = true;
                break;
            }
        }

        if (!createsItem)
            return;

        // Apply cast time multiplier
        int32 origCast = spell->GetCastTime();
        int32 newCast = int32(float(origCast) * _multiplier);

        if (newCast < 0)
            newCast = 0;

        spell->SetCastTime(newCast);
    }

private:
    float _multiplier;
};

class CraftSpeed_Module final : public WorldScript
{
public:
    CraftSpeed_Module() : WorldScript("CraftSpeed_Module") {}

    void OnBeforeConfigLoad(bool reload) override
    {
        if (!reload)
        {
            LOG_INFO("module", "[CraftSpeed] Config options:");
            LOG_INFO("module", "  CraftSpeed.Multiplier = float (default 0.50)");
        }
    }
};

void AddCraftSpeedScripts()
{
    new CraftSpeed_PlayerScript();
    new CraftSpeed_Module();
}
