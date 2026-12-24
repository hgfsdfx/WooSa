#include "WooSaGameplayTags.h"

namespace WooSaGameplayTags
{
	/* Input Tags */
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Move, "InputTag.Move");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Look, "InputTag.Look");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Jump, "InputTag.Jump");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Sprint, "InputTag.Sprint");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_LightAttack, "InputTag.LightAttack");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Dash, "InputTag.Dash");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Skill_BlinkStep, "InputTag.Skill.BlinkStep");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Skill_CloneSummon, "InputTag.Skill.CloneSummon");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Skill_WindBlast, "InputTag.Skill.WindBlast");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Skill_RightClick, "InputTag.Skill.RightClick");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Interact, "InputTag.Interact");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_TargetLock, "InputTag.TargetLock");
	
	/* Player Tags */
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_LightAttack, "Player.Ability.LightAttack");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Dash, "Player.Ability.Dash");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Skill_BlinkStep, "Player.Ability.Skill.BlinkStep");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Skill_CloneSummon, "Player.Ability.Skill.CloneSummon");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Skill_WindBlast, "Player.Ability.Skill.WindBlast");
	UE_DEFINE_GAMEPLAY_TAG(Player_Ability_Skill_RightClick, "Player.Ability.Skill.RightClick");

	UE_DEFINE_GAMEPLAY_TAG(Player_Status_PerfectDodge, "Player.Status.PerfectDodge");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Attacking, "Player.Status.Attacking");
	UE_DEFINE_GAMEPLAY_TAG(Player_Status_Fishing, "Player.Status.Fishing");

	UE_DEFINE_GAMEPLAY_TAG(Player_Cooldown_Skill_BlinkStep, "Player.Cooldown.Skill.BlinkStep");
	UE_DEFINE_GAMEPLAY_TAG(Player_Cooldown_Skill_CloneSummon, "Player.Cooldown.Skill.CloneSummon");
	UE_DEFINE_GAMEPLAY_TAG(Player_Cooldown_Skill_WindBlast, "Player.Cooldown.Skill.WindBlast");
	UE_DEFINE_GAMEPLAY_TAG(Player_Cooldown_Skill_RightClick, "Player.Cooldown.Skill.RightClick");

	UE_DEFINE_GAMEPLAY_TAG(Player_Weapon_Staff, "Player.Weapon.Staff");

	UE_DEFINE_GAMEPLAY_TAG(Player_Summon, "Player.Summon");
	UE_DEFINE_GAMEPLAY_TAG(Player_Summon_Clone, "Player.Summon.Clone");
	UE_DEFINE_GAMEPLAY_TAG(Player_Summon_Scarecrow, "Player.Summon.Scarecrow");

	/* Enemy tags */
	UE_DEFINE_GAMEPLAY_TAG(Enemy_Ability_Attack, "Enemy.Ability.Attack");

	UE_DEFINE_GAMEPLAY_TAG(Enemy_Status_Attacking, "Enemy.Status.Attacking");
	UE_DEFINE_GAMEPLAY_TAG(Enemy_Status_Deceived, "Enemy.Status.Deceived");

	/* Shared Tags */
	UE_DEFINE_GAMEPLAY_TAG(Shared_Ability_Death, "Shared.Ability.Death");

	UE_DEFINE_GAMEPLAY_TAG(Shared_Event_MeleeHit, "Shared.Event.MeleeHit");

	UE_DEFINE_GAMEPLAY_TAG(Shared_Status_Invincible, "Shared.Status.Invincible");
	UE_DEFINE_GAMEPLAY_TAG(Shared_Status_Dead, "Shared.Status.Dead");

	/* SetByCaller Tags */
	UE_DEFINE_GAMEPLAY_TAG(SetByCaller_AdditionalDamage, "SetByCaller.AdditionalDamage");
}