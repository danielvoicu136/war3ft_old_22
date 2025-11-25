//******************************************************************************
// Dwarf Hero
// *RaZz*
//
// Skill 1 - Shrapnel 
// Skill 2 - Mithril Armor ( reduce dmg cu 4,8,10,12,18,20,25)
// Skill 3 - Cartige Mecanic ( Adauga gloante din pack in incarcatoru actual 4,8,10,12,18,20,25 )
// Ultimate - Assasinate
// Ability = Adauga Gloante in incarcator ( 3 Charges )
// Pasive = Free Nades - Grenazile Arunca si dezorienteaza pt 1.5s inamicii
//
//******************************************************************************
#define ASSASINATE_ARROW_TIME 10
#define ASSASINATE_DURATION 0.1

new assasinate_arrowtimer[33];

public DW_Ult_Assasinate(iAttacker)
{
	if (!p_data_b[iAttacker][PB_ISCONNECTED])
	{
		return;
	}

	if (SM_GetSkillLevel(iAttacker, ULTIMATE_CONCUSSION) == 1)
	{ ULT_ResetCooldown(iAttacker, 45); }
	else if (SM_GetSkillLevel(iAttacker, ULTIMATE_CONCUSSION) == 2)
	{ ULT_ResetCooldown(iAttacker, 35); }
	else if (SM_GetSkillLevel(iAttacker, ULTIMATE_CONCUSSION) == 3)
	{ ULT_ResetCooldown(iAttacker, 25); }
	else if (SM_GetSkillLevel(iAttacker, ULTIMATE_CONCUSSION) == 4)
	{ ULT_ResetCooldown(iAttacker, 15); }
	ULT_Icon(iAttacker, ICON_FLASH);

	assasinate_arrow(iAttacker);

	emit_sound(iAttacker, CHAN_STATIC, g_szSounds[SOUND_ASSASINATE_FIRE], 1.0, ATTN_NORM, 0, PITCH_NORM);
	set_task(ASSASINATE_DURATION, "DW_Ult_Remove", TASK_ASSASINATE + iAttacker);

	return;
}

public DW_Ult_Remove(id)
{
	if (id >= TASK_ASSASINATE)
	{
		id -= TASK_ASSASINATE;
	}

	if (!p_data_b[id][PB_ISCONNECTED])
	{
		return;
	}
	ULT_Icon(id, ICON_HIDE);
	return;
}

// Skull Arrow 
public assasinate_arrow(id)
{
	//makes sure that the number of entities created does not exceed the maximum amount
	//of entities allowed
	if (entity_count() == get_global_int(GL_maxEntities)) {
	client_print(id, print_chat, "[WAR3FT] Cannot create more entities")
	return
	}
	//Makes an array of origin in the (x,y,z) coordinate system.
	new origin[3]
	//Makes an array of velocity, specifically in the (x,y,z) coordinate system 
	new velocity[3]
	new Float:fOrigin[3] 
	new Float:fVelocity[3]
	get_user_origin(id, origin, 1)
	new Float:minBound[3] = { -60.0, -60.0, -60.0 }  //sets the minimum bound of entity
	new Float:maxBound[3] = { 60.0, 60.0, 60.0 }    //sets the maximum bound of entity
	IVecFVec(origin, fOrigin)
	//This will make it so that the disk appears in front of the user
	new Float:viewing_angles[3]
	new distance_from_user = 40
	entity_get_vector(id, EV_VEC_angles, viewing_angles)

	fOrigin[0] += floatcos(viewing_angles[1], degrees) * distance_from_user
	fOrigin[1] += floatsin(viewing_angles[1], degrees) * distance_from_user
	fOrigin[2] += floatsin(-viewing_angles[0], degrees)// * distance_from_user

	new NewEnt = create_entity("info_target")  //Makes an object 
	entity_set_string(NewEnt, EV_SZ_classname, "assasinate_arrow") //sets the classname of the entity

	engfunc(EngFunc_SetModel, NewEnt, "models/warcraft3/assasinate_obj.mdl")

	//This will set the origin of the entity 
	entity_set_origin(NewEnt, fOrigin)

	//This will set the movetype of the entity 
	entity_set_int(NewEnt, EV_INT_movetype, MOVETYPE_NOCLIP)

	//This makes the entity touchable
	entity_set_int(NewEnt, EV_INT_solid, SOLID_TRIGGER)
	entity_set_float(NewEnt, EV_FL_scale, 0.5)
	entity_set_int(NewEnt, EV_INT_renderfx, kRenderFxNone);
	entity_set_int(NewEnt, EV_INT_rendermode, kRenderTransAdd);
	entity_set_float(NewEnt, EV_FL_renderamt, 255.0);

	//This will set the velocity of the entity 
	velocity_by_aim(id, get_pcvar_num(CVAR_wc3_dwarf_ult_speed), fVelocity)

	//converts a floating vector to an integer vector
	FVecIVec(fVelocity, velocity) 

	//Sets the size of the entity
	entity_set_size(NewEnt, minBound, maxBound)

	//Sets who the owner of the entity is
	entity_set_edict(NewEnt, EV_ENT_owner, id)

	//This will set the entity in motion 
	entity_set_vector(NewEnt, EV_VEC_velocity, fVelocity)

	new lifetime = ASSASINATE_ARROW_TIME

	message_begin(MSG_BROADCAST, SVC_TEMPENTITY)
	write_byte(22)						//TE_BEAMFOLLOW
	write_short(NewEnt)					//The entity to attach the sprite to
	write_short(g_iSprites[SPR_TRAIL])  //sprite's model
	write_byte(lifetime)				//life in 0.1 seconds
	write_byte(20)						//width of sprite
	write_byte(255)						//red
	write_byte(204)						//green
	write_byte(51)						//blue
	write_byte(155)						//brightness
	message_end()

	return
}

public touch_assasinate_arrow(pToucher, pTouched)  //This is triggered when two entites touch
{
	new aimvec[3], Float:fAimvec[3]  //This is the position where the disk collides 
	entity_get_vector(pTouched, EV_VEC_origin, fAimvec)
	FVecIVec(fAimvec, aimvec)
	new self_immune = ASSASINATE_ARROW_TIME - 2 //Gives split-second immunity

	if (pTouched == entity_get_edict(pToucher, EV_ENT_owner) && assasinate_arrowtimer[pTouched] > self_immune)
		return PLUGIN_HANDLED
			//Checks to see if entity is a player or an inanimate object. 
		if (is_user_connected(pTouched))
		{
			assasinate_effects(pToucher, pTouched, aimvec)
				return PLUGIN_CONTINUE
		}
//	assasinate_effects(pToucher, 0, aimvec)
	return PLUGIN_CONTINUE
}

public assasinate_effects(pToucher, pTouched, aimvec[3]) //effects for when disk touch
{
	new Float:fVelocity[3]
		new velocity[3]

		entity_get_vector(pToucher, EV_VEC_velocity, fVelocity)
		FVecIVec(fVelocity, velocity)

		new killer = entity_get_edict(pToucher, EV_ENT_owner)
		new victim = pTouched
		if (cs_get_user_team(victim) != cs_get_user_team(killer))
		{
			if (is_user_alive(pTouched))
			{				
				if (ITEM_Has(victim, ITEM_NECKLACE) > ITEM_NONE)
				{
					ULT_RemoveCharge(victim, 8);
				}
				else
				{
					// Stun
					p_data_b[victim][PB_STUNNED] = true;
					SHARED_SetSpeed(victim);
					set_task(get_pcvar_float(CVAR_wc3_dwarf_ult_stun), "SHARED_ResetMaxSpeed", TASK_RESETSPEED + victim);
					// Make the user glow!
					SHARED_GlowShell(victim, 255, 204, 51, 4.0, 30);
					// Sound
					emit_sound(victim, CHAN_STATIC, g_szSounds[SOUND_ASSASINATE_HIT], 1.0, ATTN_NORM, 0, PITCH_NORM);
					Damage_ultimata(killer, victim);
					set_task(1.0, "Damage_ultimata", TASK_ASSASINATE_DMG + victim);
				}
				if (find_ent_by_owner(-1, "assasinate_arrow", killer) != 0)
				{
					remove_entity(find_ent_by_owner(-1, "assasinate_arrow", killer))
				}
			}
		}
}
		
public Damage_ultimata(killer, victim)
{	
	WC3_Damage(victim, killer, get_pcvar_num(CVAR_wc3_dwarf_ult_dmg), CSW_IMMOLATE, -1);
}

DW_SkillsOffensive(iAttacker, iVictim, iWeapon)
{
	if (p_data[iAttacker][P_RACE] != RACE_DWARF) return;
	if (!(SHARED_IsGrenade(iWeapon))) return;
	// Nades Effect
	static iSkillLevel;
	iSkillLevel = SM_GetSkillLevel(iAttacker, SKILL_MITHRIL);
	if (iSkillLevel > 0)
	{
		if (gIndex[iAttacker] == -1) return;

		new Float:aorigin[3], vorigin[3], parm[4], distance;

		get_user_origin(iVictim, vorigin);

		emit_sound(iVictim, CHAN_STATIC, "turret/tu_die.wav", 1.0, ATTN_NORM, 0, PITCH_NORM);
		entity_get_vector(iAttacker, EV_VEC_origin, aorigin);

		new iAttackerOrigin[3];
		iAttackerOrigin[0] = floatround(aorigin[0]);
		iAttackerOrigin[1] = floatround(aorigin[0]);

		distance = get_distance(iAttackerOrigin, vorigin)
			distance = distance ? distance : 1	// Avoid dividing by 0

			parm[0] = ((floatround(aorigin[0]) - vorigin[0]) / distance) * 400
			parm[1] = ((floatround(aorigin[1]) - vorigin[1]) / distance) * 400
			parm[2] = iVictim
			parm[3] = iAttacker

			// Ridica
			set_pev(iVictim, pev_velocity, { 0.0, 0.0, 250.0 });

		// Arunca
		set_task(0.1, "move_enemy", TASK_DWARPUSHISH + iVictim, parm, 4)
	}	
}

// Shrapnel
DW_SkillsOffensive_Shrapnel(iAttacker, iVictim)
{
	static iSkillLevel;
	iSkillLevel = SM_GetSkillLevel(iAttacker, SKILL_GRENADES);
	if (iSkillLevel > 0)
	{
		if (random_float(0.0, 1.0) <= p_grenades[iSkillLevel-1])
		{
			emit_sound(iAttacker, CHAN_STATIC, g_szSounds[SOUND_SHRAPNEL_FIRE], 1.0, ATTN_NORM, 0, PITCH_NORM);
			emit_sound(iVictim, CHAN_STATIC, g_szSounds[SOUND_SHRAPNEL_DOT], 1.0, ATTN_NORM, 0, PITCH_NORM);
			new id = iAttacker;
			Shrapnel_Particle(id);
			Shrapnel(iAttacker, iVictim);
		}
	}
}

public Shrapnel( iCaster, iTarget )
{
	emit_sound(iCaster, CHAN_STATIC, g_szSounds[SOUND_SHRAPNEL_FIRE], 1.0, ATTN_NORM, 0, PITCH_NORM);

	// Emit sound and create the fire exploding effect on the player

	new vTargetOrigin[3];
	get_user_origin(iTarget, vTargetOrigin);

	Create_ScreenShake(iTarget, (10 << 12), (2 << 12), (5 << 12));

	WC3_Damage(iTarget, iCaster, get_pcvar_num(CVAR_wc3_dwarf_shrap_dmg), CSW_IMMOLATE, -1);

	new parm_DoT[3];
	parm_DoT[0] = iCaster;
	parm_DoT[1] = iTarget;
	parm_DoT[2] = 1;

	// Start the ultimate DoT

	new TaskId = TASK_BURNING + iTarget;
	set_task(1.0, "Shrapnel_DoT", TaskId, parm_DoT, 3);

	return PLUGIN_HANDLED;
}

// Shrapnel DoT
public Shrapnel_DoT(parm_DoT[3])
{
	new iCaster = parm_DoT[0];
	new iTarget = parm_DoT[1];
	new iCounter = parm_DoT[2];

	// Stop DoT if the max number of ticks is reached

	if (iCounter > get_pcvar_num(CVAR_wc3_dwarf_shrap_dottime))
	{
		Shrapnel_Remove(iTarget);
		return PLUGIN_HANDLED;
	}

	// Emit sound and show the burning effect on the player

	new vTargetOrigin[3];
	get_user_origin(iTarget, vTargetOrigin);

	Create_TE_SPRITE(vTargetOrigin, g_iSprites[SPR_SHRAPNEL_DOT], 3, 200);

	// Do the DoT damage
	WC3_Damage(iTarget, iCaster, get_pcvar_num(CVAR_wc3_dwarf_shrap_dotdmg), CSW_IMMOLATE, -1)
		// If the target is still alive after this, make their screen glow red and start the task again
		if (is_user_alive(iTarget))
		{
			p_data[iTarget][PB_ISBURNING] = true;

			Create_ScreenFade(iTarget, (1 << 10), (1 << 10), (1 << 12), 205, 0, 0, 120);

			parm_DoT[2]++;

			set_task(1.0, "Shrapnel_DoT", TASK_BURNING + iTarget, parm_DoT, 3);

		}

	return PLUGIN_HANDLED;
}

// Remove Shrapnel DoT
Shrapnel_Remove(iTarget)
{
	// Clear global variables and stop the DoT task

	p_data[iTarget][PB_ISBURNING] = false;

	new TaskId = TASK_BURNING + iTarget;
	remove_task(TaskId, 0);

	return PLUGIN_HANDLED;
}

// Visual Shrapnel
public Shrapnel_Particle(id) {
	static Victim, iBody, iEndOrigin[3], iBeamOrigin[3];
	get_user_origin(id, iBeamOrigin, 3);
	get_user_origin(id, iEndOrigin, 3);
	message_begin(MSG_BROADCAST, SVC_TEMPENTITY);
	write_byte(TE_BEAMENTPOINT);
	write_short(id | 0x1000);
	write_coord(iBeamOrigin[0]);			// Start X
	write_coord(iBeamOrigin[1]);			// Start Y
	write_coord(iBeamOrigin[2]);			// Start Z
	write_short(g_iSprites[SPR_SHRAPNEL]);	// Sprite
	write_byte(1);      					// Start frame				
	write_byte(2);     						// Frame rate					
	write_byte(5);							// Life
	write_byte(20);   						// Line width				
	write_byte(0);    						// Noise
	write_byte(204); 						// Red
	write_byte(0);							// Green
	write_byte(0);							// Blue
	write_byte(150);     					// Brightness					
	write_byte(25);      					// Scroll speed					
	message_end();

	message_begin(MSG_BROADCAST, SVC_TEMPENTITY);
	write_byte(3);
	write_coord(iEndOrigin[0]);
	write_coord(iEndOrigin[1]);
	write_coord(iEndOrigin[2]);
	write_short(g_iSprites[SPR_ROOT]);
	write_byte(1);
	write_byte(15);
	write_byte(4);
	message_end();

	get_user_aiming(id, Victim, iBody);

	new iEnt = create_entity("info_target");

	static Float:flOrigin[3];
	IVecFVec(iEndOrigin, flOrigin);
	entity_set_origin(iEnt, flOrigin);
	remove_entity(iEnt);
	if (is_user_connected(Victim)) {
		new Float:aimOrigin2[3];
		aimOrigin2[0] = float(iEndOrigin[0]);
		aimOrigin2[1] = float(iEndOrigin[1]);
		aimOrigin2[2] = float(iEndOrigin[2]);

		//make_blood(aimOrigin2, etherealdamage, Victim);
		//make_knockback(Victim, aimOrigin2, etherealknockback*etherealdamag);
		if (pev(Victim, pev_health) > get_pcvar_num(CVAR_wc3_dwarf_shrap_dmg) && is_user_alive(Victim) && get_user_team(Victim) != get_user_team(id)) {
			SHARED_GlowShell(Victim, 204, 0, 0, 1.0, 50);
		}
	}
	else if (is_valid_ent(Victim) && get_user_team(id) != pev(Victim, pev_team)) {
		
	}

}

// Cartridge Spell
public DW_Reload(id)
{

	new iClip, iAmmo, sWpnName[32]
	new iWpnNum = get_user_weapon(id, iClip, iAmmo)

	static iSkillLevel;
	iSkillLevel = SM_GetSkillLevel(id, SKILL_AMMO)
		if (iWpnNum != CSW_C4 && iWpnNum != CSW_KNIFE && iWpnNum != CSW_HEGRENADE && iWpnNum != CSW_SMOKEGRENADE && iWpnNum != CSW_FLASHBANG && (iSkillLevel > 0))
		{
			get_weaponname(iWpnNum, sWpnName, 31)

			new iWpnIdx = -1

			while ((iWpnIdx = find_ent_by_class(iWpnIdx, sWpnName)) != 0)
			{
				if (id == entity_get_edict(iWpnIdx, EV_ENT_owner))
				{
					if (iDwarfReload[id] > 0)
					{
						new iClipAmmo, unused;
						get_user_ammo(id, iWpnNum, iClipAmmo, unused)

						new iBPAmmo = cs_get_user_bpammo(id, iWpnNum);
						new iAddAmmo = p_ammoclip[iSkillLevel-1];

						if (iBPAmmo > 0)
						{
							iDwarfReload[id]--;
							if (iBPAmmo < iAddAmmo)
							{
								iAddAmmo = iBPAmmo;
							}
							cs_set_user_bpammo(id, iWpnNum, iBPAmmo - iAddAmmo)
							cs_set_weapon_ammo(iWpnIdx, iAddAmmo + iClipAmmo)
							emit_sound(id, CHAN_STATIC, g_szSounds[SOUND_GNOME_CARTRINGE], 1.0, ATTN_NORM, 0, PITCH_NORM);
							ChatColor(id, "!g* [!t WAR3FT!g ] Charge successfully performed, %d remaining charges.", iDwarfReload[id]);
						}
						else
						{
							ChatColor(id, "!g* [!t WAR3FT!g ] Not enough ammo, or failed to make a charge.");
						}

					}
					else
					{
						ChatColor(id, "!g* [!t WAR3FT!g ] You are entitled to three charges, remaining charges 0.");
					}
						break
				}
			}
		}
	return;
}

// Free Nades
public dwarf_ammo_grenade(id)
{
	static iSkillLevel;
	iSkillLevel = SM_GetSkillLevel(id, SKILL_GRENADES);
	if (is_user_alive(id) && p_data[id][P_RACE] == RACE_DWARF && iSkillLevel > 0 && g_bGrenadeDisabled == false)
	{
		new iParm[2]
			iParm[0] = id
			iParm[1] = -1

			new iGrenadeType = read_data(1)
			new iGrenadeCount = read_data(2)

			if ((iGrenadeType == 12 || iGrenadeType == 11) && iGrenadeCount == 0 && g_bGrenadeDisabled == false)
			{
				if (iGrenadeType == 12 && iDwarfGrenades[id][0] < p_mitharmor[iSkillLevel - 1])
					iParm[1] = 1
				else if (iGrenadeType == 11 && iDwarfGrenades[id][1] < p_mitharmor[iSkillLevel - 1])
					iParm[1] = 2

					if (iParm[1] != -1)
						set_task(2.5, "dwarf_ammogrenade_give", TASK_DWARFNADE + id, iParm, 2)
			}
	}

	return;
}

// Give Grenades
public dwarf_ammogrenade_give(iParm[2])
{
	if (is_user_alive(iParm[0]) && g_bGrenadeDisabled == false)
	{
		if (iParm[1])
			iDwarfGrenades[iParm[0]][iParm[1] - 1]++

			if (iParm[1] == 0)
			{
				give_item(iParm[0], "weapon_hegrenade")
				give_item(iParm[0], "weapon_flashbang")
				give_item(iParm[0], "weapon_smokegrenade")
			}
			else if (iParm[1] == 1)
			{
				give_item(iParm[0], "weapon_hegrenade")
			}
			else if (iParm[1] == 2)
			{
				give_item(iParm[0], "weapon_flashbang")
			}
	}
	return;
}

// Toss Enemy and Damage
public move_enemy(parm[])
{
	new victim = parm[2]
		//new id = parm[3]

	new Float:fl_velocity[3];
	fl_velocity[0] = float(parm[0]);
	fl_velocity[1] = float(parm[1]);
	fl_velocity[2] = 250.0;
	set_pev(victim, pev_velocity, fl_velocity)

		entity_set_float(victim, EV_FL_friction, 0.40)
		set_task(0.5, "dw_stabilizeaza", TASK_DWARFICE + victim)

}

// Set Enemy back to normal
public dw_stabilizeaza(id)
{
	id -= TASK_DWARFICE;
	if (is_user_connected(id))
	{
		entity_set_float(id, EV_FL_friction, 1.0)
	}
}