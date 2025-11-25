//******************************************************************************
//  Hero
// *RaZz*
//
// Skill 1 
// Skill 2 
// Skill 3 
// Ultimate 
// Ability 
// Pasive 
//
//******************************************************************************
new iEntity;

public Tank_Scut(id)
{
	if (!p_data_b[id][PB_ISCONNECTED])
	{
		return;
	}

	if (SM_GetSkillLevel(id, ULTIMATE_TANK_SHIELD) == 1)
	{ ULT_ResetCooldown(id, 45); }
	else if (SM_GetSkillLevel(id, ULTIMATE_TANK_SHIELD) == 2)
	{ ULT_ResetCooldown(id, 35); }
	else if (SM_GetSkillLevel(id, ULTIMATE_TANK_SHIELD) == 3)
	{ ULT_ResetCooldown(id, 25); }
	else if (SM_GetSkillLevel(id, ULTIMATE_TANK_SHIELD) == 4)
	{ ULT_ResetCooldown(id, 15); }

	ULT_Icon(id, ICON_FLASH);

	new player[3];
	get_user_origin(id, player, 0);

	new args[4];
	args[0] = id;
	args[1] = player[0];
	args[2] = player[1];
	args[3] = player[2];

	crear_ent(args);
	return;
}

public crear_ent(args[])
{
	new Float:arg2[3]
	new id = args[0];
	new coord[3];
	coord[0] = args[1];
	coord[1] = args[2];
	coord[2] = args[3] + 1;

	// Create entitity
	iEntity = create_entity("info_target")
	engfunc(EngFunc_SetModel, iEntity, "models/warcraft3/plasma_shield.mdl")
	entity_set_string(iEntity, EV_SZ_classname, "shield_entity")
	entity_set_int(iEntity, EV_INT_renderfx, kRenderFxGlowShell)
	entity_set_int(iEntity, EV_INT_rendermode, kRenderTransAlpha)
	entity_set_vector(iEntity, EV_VEC_origin, Float:coord)
	entity_set_edict(iEntity, EV_ENT_aiment, id)
	entity_set_byte(iEntity, EV_BYTE_controller1, 127)
		entity_get_vector(id, EV_VEC_absmin, arg2)
		entity_set_vector(iEntity, EV_VEC_absmin, arg2)
		entity_get_vector(id, EV_VEC_absmax, arg2)
		entity_set_vector(iEntity, EV_VEC_absmax, arg2)
		entity_get_vector(id, EV_VEC_mins, arg2)
		entity_set_vector(iEntity, EV_VEC_mins, arg2)
		entity_get_vector(id, EV_VEC_maxs, arg2)
		entity_set_vector(iEntity, EV_VEC_maxs, arg2)
		entity_get_vector(id, EV_VEC_size, arg2)
		entity_set_vector(iEntity, EV_VEC_size, arg2)
	entity_set_int(iEntity, EV_INT_sequence, 1)
	entity_set_float(iEntity, EV_FL_framerate, 1.0)
//	entity_set_origin(iEntity, Float:coord)
	entity_set_int(iEntity, EV_INT_movetype, MOVETYPE_FOLLOW)
	entity_set_float(iEntity, EV_FL_takedamage, 1.0)
	entity_set_float(iEntity, EV_FL_dmg_take, 1.0)
	entity_set_float(iEntity, EV_FL_health, 1000.0)
	entity_set_int(iEntity, EV_INT_solid, SOLID_TRIGGER)
	entity_set_size(iEntity, Float:{-100.0, -100.0, -100.0}, Float:{100.0, 100.0, 100.0})
//	set_cd(cd, CD_Origin, Float:{ 0.0, 0.0, 0.0 })
	
	entity_set_float(iEntity, EV_FL_renderamt, 255.0)
//	fm_entity_set_visibility(iEntity, 0);

	if (is_valid_ent(iEntity))
	{
		new Float:vColor[3]

		for (new i; i < 3; i++)
		vColor[i] = random_float(100.0, 255.0)

		entity_set_vector(iEntity, EV_VEC_rendercolor, vColor)
	}
//	set_task(10.0, "DeleteEntity", iEntity + id)
	ULT_Icon(id, ICON_HIDE);
	return PLUGIN_CONTINUE;
}

public fwd_AddToFullPack(entState, e, ent, host, iHostFlags, iPlayer, pSet) {
		if (ent == iEntity)
		{
			new Float: playerOrigin[3];
			pev(host, pev_origin, playerOrigin);
			set_es(entState, ES_Origin, playerOrigin);
			// host isnt g_iPlayer, he shouldnt see that entity 
			set_es(entState, ES_RenderMode, kRenderTransAlpha)
			set_es(entState, ES_RenderAmt, 255)
		}
	return
}