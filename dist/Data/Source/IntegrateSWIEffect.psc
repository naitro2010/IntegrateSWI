Scriptname IntegrateSWIEffect extends ActiveMagicEffect

Event OnEffectStart(Actor akTarget, Actor akCaster)
    ; Runs when the effect hits or begins
    Quest z=Game.GetFormFromFile(0xf624,"Devious Devices - Integration.esm") as Quest
    zadLibs zq=z as zadLibs;
    if akTarget.wornhaskeyword(zq.zad_DeviousHeavyBondage)
        akTarget.AddItem(Game.GetFormFromFile(0x800,"IntegrateSWI.esp") as Armor,1)
    Else
        akTarget.EquipItem(Game.GetFormFromFile(0x800,"IntegrateSWI.esp") as Armor,false,true)
        zq.StartBoundEffects(akTarget)
        zq.stripweapons(akTarget)
    EndIf
EndEvent

Event OnEffectFinish(Actor akTarget, Actor akCaster)
    Quest z=Game.GetFormFromFile(0xf624,"Devious Devices - Integration.esm") as Quest
    zadLibs zq=z as zadLibs;
    akTarget.RemoveItem(Game.GetFormFromFile(0x800,"IntegrateSWI.esp") as Armor,1,true)
    if !akTarget.wornhaskeyword(zq.zad_deviousHeavyBondage)
        zq.StopBoundEffects(akTarget)
    endif
EndEvent
