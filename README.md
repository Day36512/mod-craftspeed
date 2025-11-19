Craftspeed is an AzerothCore module that globally modifies the cast speed of crafting and tradeskill spells. Any spell that creates an item and requires reagent1 > 0 (DBC Reagent[0]) will have its cast time automatically scaled by a configurable multiplier.

✨ Features

⚡ Automatically speeds up all crafting spells

Matches spells with:

SPELL_EFFECT_TRADE_SKILL

SPELL_EFFECT_CREATE_ITEM

SPELL_EFFECT_CREATE_ITEM_2

And Reagent[0] > 0 (i.e., reagent #1 must be required)

🔧 Globally applied at world startup

No SpellScripts required

No per-player hooks

No per-cast or runtime overhead

💡 Zero performance impact

One-time DBC scan at server startup

Cast-time lookups remain unchanged

Pure constant modification: efficient and safe

📄 Configurable multiplier

Adjust in mod_crafting_casttime.conf

Examples:

1.0 – normal speed

0.5 – twice as fast

0.25 – four times faster

0.01 – almost instant
