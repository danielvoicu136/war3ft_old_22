//******************************************************************************
// Razor Hero
// *RaZz*
//
// Skill 1 - Plasma Field (% sa curenteze targetu / sare in 200 range) 5 dmg
// Skill 2 - Unstable Current ( % sa dea Hex la cine te ataca) + 5 dmg
// Skill 3 - Static Link ( % sa furi gloante cu fiecare hit )
// Ultimate  - Eye of the Storm ( Armed / Activate - Face un cerc sub target (Armed) sau activat unde ai tinta) 10 sec duratie 10dmg /s
//
//******************************************************************************
#define PLASMA_LINEWIDTH 20
#define PLASMA_RANGE 200

// Ultimata Eye of the Storm
//******************************************************************************
public RZ_Eye_Of_Storm(iAttacker, iVictim)
{
	new id = iAttacker;
	
	if (!p_data_b[id][PB_ISCONNECTED])
	{
		return;
	}

	if (SM_GetSkillLevel(id, ULTIMATE_EYE_OF_STORM) == 1)
	{ ULT_ResetCooldown(id, 45); }
	else if (SM_GetSkillLevel(id, ULTIMATE_EYE_OF_STORM) == 2)
	{ ULT_ResetCooldown(id, 35); }
	else if (SM_GetSkillLevel(id, ULTIMATE_EYE_OF_STORM) == 3)
	{ ULT_ResetCooldown(id, 25); }
	else if (SM_GetSkillLevel(id, ULTIMATE_EYE_OF_STORM) == 4)
	{ ULT_ResetCooldown(id, 15); }

	CastForceField(iAttacker, iVictim);
	emit_sound(iAttacker, CHAN_STATIC, g_szSounds[SOUND_EYE_OF_STORM_CAST], 1.0, ATTN_NORM, 0, PITCH_NORM);
	return;
}

public CastForceField(id, iVictim)
{
		new real = iVictim;
		new vecTarget[3], vecPlayer[3];
		get_user_origin(id, vecTarget, 3);
		get_user_origin(id, vecPlayer, 1);

		new args[6];
		args[0] = id;														// Id
		args[1] = get_pcvar_num(CVAR_wc3_eye_storm_radius);					// Radius
		args[2] = get_pcvar_num(CVAR_wc3_eye_storm_dmgtic);					// Damage Tic		

		if (real > 0)
		{
			new cordTarget[3], secCoord[3];
			get_user_origin(real, cordTarget, 0);

			args[3] = secCoord[0] = cordTarget[0];
			args[4] = secCoord[1] = cordTarget[1];
			args[5] = secCoord[2] = cordTarget[2] - 35;
			FieldEffect(secCoord);
		}
		else
		{
			args[3] = vecTarget[0];
			args[4] = vecTarget[1];
			args[5] = vecTarget[2] + 5;
			FieldEffect(vecTarget);
		}

		new iDuratie = get_pcvar_num(CVAR_wc3_eye_storm_duration);			// Duration
		new iDamageTot = get_pcvar_num(CVAR_wc3_eye_storm_dmgtotal);		// Damage TOTAL
		new iDmg = get_pcvar_num(CVAR_wc3_eye_storm_dmgtic);				// Damage Tic		

		new Float:iSpeed;

		//Calculeaza Viteza la puls ( duratie * damage / damage total )
		iSpeed = float(iDuratie * iDmg) / float(iDamageTot);

		//Calculeaza de cate pulsuri are nevoie sa faca damageul total
		new iTimes = floatround(1.0 / iSpeed * float(iDmg));
	
		Create_TE_BEAMPOINTS(vecPlayer, vecTarget, g_iSprites[SPR_LIGHTNING], 1, 5, 10, 10, 20, 255, 255, 255, 100, 100);
		set_task(iSpeed, "TaskForceField", TASK_FORCEFIELD_ON + id, args, 6, "a", iTimes);
}

public TaskForceField(args[])
{
	new id = args[0];
	new iRadius = args[1];
	new iDamage = args[2];
	
	new vecTarget[3];

	vecTarget[0] = args[3];
	vecTarget[1] = args[4];
	vecTarget[2] = args[5];

	new vecSpot[3], arieshock[3];

	new Float:fDegree, Float:fRadius;
	fDegree = random_float(0.0, 360.0);
	fRadius = random_float(0.0, float(iRadius));

	vecSpot[0] = vecTarget[0] + floatround(floatcos(fDegree) * fRadius);
	vecSpot[1] = vecTarget[1] + floatround(floatsin(fDegree) * fRadius);
	vecSpot[2] = vecTarget[2];

	arieshock[0] = vecTarget[0];
	arieshock[1] = vecTarget[1];
	arieshock[2] = vecTarget[2] + 150;

	Create_TE_BEAMCYLINDER(vecTarget, vecTarget, arieshock, g_iSprites[SPR_SHOCKWAVE], 0, 0, 10, 5, 0, 0, 255, 255, 255, 0);

	new players[32], numberofplayers;
	get_players(players, numberofplayers, "a");
	new vecOrigin[3];

	for (new i = 0; i < numberofplayers; i++)
	{
		get_user_origin(players[i], vecOrigin);

		if (get_distance(vecOrigin, vecTarget) < iRadius && vecTarget[2] - 150 < vecOrigin[2] < vecTarget[2] + 150)
		{		// Is user alive and not in the same team?
			if (is_user_alive(players[i]) && cs_get_user_team(players[i]) != cs_get_user_team(id)) 
			{		// Player has necklace?
				if (ITEM_Has(players[i], ITEM_NECKLACE) > ITEM_NONE) 
				{		// Remove necklace charge
						ULT_RemoveCharge(players[i], 9); 
				}
				else
				{
					// DAMAGE
					WC3_Damage(players[i], id, iDamage, CSW_EYE_OF_STORM, -1);
					// Sound
					emit_sound(players[i], CHAN_STATIC, g_szSounds[SOUND_EYE_OF_STORM], 1.0, ATTN_NORM, 0, PITCH_NORM);
					// Screen Fade
					Create_ScreenFade(players[i], (1 << 10), (1 << 10), (1 << 12), 255, 255, 255, 80);
					// Make the user glow!
					SHARED_GlowShell(players[i], 255, 204, 51, 4.0, 30);
						
				}
			}
		}
	}
}

public FieldEffect(vecTarget[3])
{
	// Get the user's origin
	new vOrigin[3];
	vOrigin[0] = vecTarget[0];
	vOrigin[1] = vecTarget[1];
	vOrigin[2] = vecTarget[2];
//	get_user_origin(id, vOrigin);

	new iStart[3], iEnd[3], iHeight;
	new iRadius = get_pcvar_num(CVAR_wc3_eye_storm_radius), iCounter = 0;
	new x1, y1, x2, y2;

	// Some sweet crap that I don't understand courtesy of SpaceDude - draws the "cylinder" around the player
	while (iCounter <= 7)
	{
		if (iCounter == 0 || iCounter == 8)
			x1 = -iRadius;
		else if (iCounter == 1 || iCounter == 7)
			x1 = -iRadius * 100 / 141;
		else if (iCounter == 2 || iCounter == 6)
			x1 = 0;
		else if (iCounter == 3 || iCounter == 5)
			x1 = iRadius * 100 / 141
		else if (iCounter == 4)
			x1 = iRadius

			if (iCounter <= 4)
				y1 = sqroot(iRadius*iRadius - x1*x1);
			else
				y1 = -sqroot(iRadius*iRadius - x1*x1);

		++iCounter;

		if (iCounter == 0 || iCounter == 8)
			x2 = -iRadius;
		else if (iCounter == 1 || iCounter == 7)
			x2 = -iRadius * 100 / 141;
		else if (iCounter == 2 || iCounter == 6)
			x2 = 0;
		else if (iCounter == 3 || iCounter == 5)
			x2 = iRadius * 100 / 141;
		else if (iCounter == 4)
			x2 = iRadius;

		if (iCounter <= 4)
			y2 = sqroot(iRadius*iRadius - x2*x2);
		else
			y2 = -sqroot(iRadius*iRadius - x2*x2);

		iHeight = iCounter;

		while (iHeight > 0)
		{

			iStart[0] = vOrigin[0] + x1;
			iStart[1] = vOrigin[1] + y1;
			iStart[2] = vOrigin[2] + iHeight;
			iEnd[0] = vOrigin[0] + x2;
			iEnd[1] = vOrigin[1] + y2;
			iEnd[2] = vOrigin[2] + iHeight;

			Create_TE_BEAMPOINTS(iStart, iEnd, g_iSprites[SPR_BEAM], 0, 0, (get_pcvar_num(CVAR_wc3_eye_storm_duration) * 10 + 5), 10, 0, 255, 255, 255, 155, 0);

			iHeight -= 18;
		}
	}

	return;
}
// Defensive Unstable Current
//******************************************************************************
RZ_SkillsDefensive(iAttacker, iVictim)
{
	static iSkillLevel;
	iSkillLevel = SM_GetSkillLevel(iVictim, SKILL_UNSTABLE_CURRENT);
	if (iSkillLevel > 0 && is_user_alive(iAttacker))
	{
		if (random_float(0.0, 1.0) <= p_unstable_current[iSkillLevel - 1])
		{
			p_data_b[iAttacker][PB_HEXED] = true;
			p_data_b[iAttacker][PB_SLOWED] = true;

			// Slow the user's speed
			SHARED_SetSpeed(iAttacker);

			// Set the user's gravity
			SHARED_SetGravity(iAttacker);

			// Set the user's rendering
			SHARED_INVIS_Set(iAttacker);

			// Remove user's devotion aura
			new iHealth = get_user_health(iAttacker);
			if (iHealth - g_HU_DevotionAuraGiven[iAttacker] < 0)
			{
				if (is_user_alive(iAttacker))
					set_user_health(iAttacker, 1);
			}
			else
			{
				set_user_health(iAttacker, iHealth - g_HU_DevotionAuraGiven[iVictim]);
			}
			g_HU_DevotionAuraGiven[iAttacker] = 0;

			// Sunet la Atacator
			emit_sound(iAttacker, CHAN_STATIC, g_szSounds[SOUND_UNSTABLE_CURRENT], 1.0, ATTN_NORM, 0, PITCH_NORM);
			// Fulger grafic de la victima spre atacator
			shock_effect(iVictim, iAttacker, 10)
			// Damage
			WC3_Damage(iAttacker, iVictim, get_pcvar_num(CVAR_wc3_unstable_dmg), CSW_UNSTABLE_CURRENT, -1);
			// Scoate Hex
			set_task( get_pcvar_float(CVAR_wc3_unstable_duration), "_RZ_RemoveHex", TASK_HEX + iAttacker);
		}
	}
}

public _RZ_RemoveHex(id)
{
	id -= TASK_HEX;

	if (!p_data_b[id][PB_ISCONNECTED])
	{
		return PLUGIN_HANDLED;
	}

	p_data_b[id][PB_CAN_RENDER] = true;
	p_data_b[id][PB_HEXED] = false;

	if (is_user_alive(id))
	{
		// Reset the user's speed
		SHARED_ResetMaxSpeed(id);

		// Reset the user's gravity
		SHARED_SetGravity(id);

		// Reset the user's rendering
		SHARED_INVIS_Set(id);

		// Reset the user's devotion aura
		HU_DevotionAura(id);

		emit_sound(id, CHAN_STATIC, g_szSounds[SOUND_UNSTABLE_CURRENT], 1.0, ATTN_NORM, 0, PITCH_NORM);
	}

	return PLUGIN_HANDLED;
}

shock_effect(id, targetid, linewidth)
{
	message_begin(MSG_BROADCAST, SVC_TEMPENTITY)
		write_byte(8)
		write_short(id)							// start entity
		write_short(targetid)					// entity
		write_short(g_iSprites[SPR_LIGHTNING])	// model
		write_byte(0) 							// starting frame
		write_byte(15)  						// frame rate
		write_byte(2)  							// life
		write_byte(linewidth)					// line width
		write_byte(10)  						// noise amplitude
		write_byte(255)							// r, g, b
		write_byte(255)							// r, g, b
		write_byte(255)							// r, g, b
		write_byte(255)							// brightness
		write_byte(0)							// scroll speed
		message_end()
}

// Offensive Plasma Field // Static Link
//******************************************************************************
RZ_SkillsOffensive(iAttacker, iVictim, iHitPlace)
{
	new iClipAttacker, iClipVictim, iAmmoAttacker, iAmmoVictim, sWpnName[32]
	new iWpnNumAttacker = get_user_weapon(iAttacker, iClipAttacker, iAmmoAttacker)
	new iWpnNumVictim = get_user_weapon(iVictim, iClipVictim, iAmmoVictim)
	static iSkillLevel;

	// Static Link
	iSkillLevel = SM_GetSkillLevel(iAttacker, SKILL_STATIC);
	if (iSkillLevel > 0)
	{
		if (random_float(0.0, 1.0) <= p_static_link_p[iSkillLevel - 1])
		{
			if (iWpnNumVictim != CSW_C4 && iWpnNumVictim != CSW_KNIFE && iWpnNumVictim != CSW_HEGRENADE && iWpnNumVictim != CSW_SMOKEGRENADE && iWpnNumVictim != CSW_FLASHBANG && (iSkillLevel > 0)
				&& iWpnNumAttacker != CSW_C4 && iWpnNumAttacker != CSW_KNIFE && iWpnNumAttacker != CSW_HEGRENADE && iWpnNumAttacker != CSW_SMOKEGRENADE && iWpnNumAttacker != CSW_FLASHBANG)
			{
				get_weaponname(iWpnNumAttacker, sWpnName, 31)
					new iWpnIdx = -1

					while ((iWpnIdx = find_ent_by_class(iWpnIdx, sWpnName)) != 0)
					{
						if (iAttacker == entity_get_edict(iWpnIdx, EV_ENT_owner))
						{
							new iClipAmmo, unused;
							get_user_ammo(iAttacker, iWpnNumAttacker, iClipAmmo, unused)

							new iBPAmmo = cs_get_user_bpammo(iAttacker, iWpnNumAttacker);
							new iAddAmmo = p_static_link;

							// Does it have ammo in backpack?
							if (iBPAmmo > 0)
							{	// Ammo is less than the ammount we need to steal?
								if (iBPAmmo < iAddAmmo)
								{	// Steall all then
									iAddAmmo = iBPAmmo;
								}
								// Get ammo from opponent
								cs_set_user_bpammo(iVictim, iWpnNumAttacker, iBPAmmo - iAddAmmo)
								// Put ammo in clip
								cs_set_weapon_ammo(iWpnIdx, iAddAmmo + iClipAmmo)
								// Sound
								emit_sound(iAttacker, CHAN_STATIC, g_szSounds[SOUND_STATIC_LINK], 1.0, ATTN_NORM, 0, PITCH_NORM);
								// Chat Warning
							}
							else
							{
								ChatColor(iAttacker, "!g* [!t WAR3FT!g ] Opponent does not have any ammo to steal.");
							}
						}
					}
			}
		}
	}

	// Plasma Field
	iSkillLevel = SM_GetSkillLevel(iAttacker, SKILL_PLASMA);
	if (iSkillLevel > 0)
	{
		if (random_float(0.0, 1.0) <= p_plasma_field[iSkillLevel - 1])
		{
			OR_ULT_ChainEffect(iAttacker, iVictim, PLASMA_LINEWIDTH, get_pcvar_num(CVAR_wc3_plasma_dmg), iHitPlace);

			new parm[5];
			parm[0] = iVictim;
			parm[1] = get_pcvar_num(CVAR_wc3_plasma_dmg);
			parm[2] = PLASMA_LINEWIDTH;
			parm[3] = iAttacker;
			parm[4] = iHitPlace;

			set_task(0.2, "_RZ_PlasmaField", TASK_LIGHTNING + iVictim, parm, 5);
		}
	}
}

public _RZ_PlasmaField(parm[5])
{
	// parm[0] = enemy
	// parm[1] = damage
	// parm[2] = linewidth
	// parm[3] = caster
	// parm[4] = bodypart

	new iEnemy = parm[0];

	if (!p_data_b[iEnemy][PB_ISCONNECTED])
	{
		return;
	}

	new iAttacker = parm[3];
	new iHitPlace = parm[4];
	new iCasterTeam = get_user_team(iAttacker)
	new vOrigin[3];

	get_user_origin(iEnemy, vOrigin);

	new players[32], numberofplayers;
	get_players(players, numberofplayers, "a");

	new i, iVictim = 0;
	new iClosestTarget = 0, iClosestDistance = 0;
	new iDistanceBetween = 0;
	new vTargetOrigin[3]

		// Loop through every player
		for (i = 0; i < numberofplayers; i++)
		{
			iVictim = players[i];

			// Make sure our target player isn't on the same team!
			if (get_user_team(iVictim) != iCasterTeam)
			{
				get_user_origin(iVictim, vTargetOrigin)
				iDistanceBetween = get_distance(vOrigin, vTargetOrigin);
				p_data_b[iVictim][PB_PLASMAHIT] = true;

				// Verify the user is within range and has not been previously hit
				if (iDistanceBetween < PLASMA_RANGE && !p_data_b[iVictim][PB_PLASMAHIT])
				{
					// This user is closest!! Lets make a note of this...
					if (iDistanceBetween < iClosestDistance || iClosestTarget == 0)
					{
						iClosestDistance = iDistanceBetween;
						iClosestTarget = iVictim;
					}
				}//end distance/hit check
			}//end team check
		}//end for

	// Then we have a valid target!!!
	if (iClosestTarget)
	{
		// Damage should be decreased by 2/3 on each jump
		parm[1] = floatround(float(parm[2]) * 2 / 3);

		// Decrease line width as well
		parm[2] = floatround(float(parm[2]) * 2 / 3);

		// Display the actual lightning
		RZ_PlasmaFieldEffect(iAttacker, iClosestTarget, parm[2], parm[1], iHitPlace);

		// Lets call this again on our next target!
		parm[0] = iClosestTarget;
		set_task(0.2, "_RZ_PlasmaField", TASK_LIGHTNINGNEXT + iAttacker, parm, 5);
	}

	// No valid target found - reset all lightning hit variables
	else
	{
		for (i = 0; i < numberofplayers; i++)
		{
			iVictim = players[i];

			p_data_b[iVictim][PB_PLASMAHIT] = false;
		}
	}

	return;
}

public RZ_PlasmaFieldEffect(iAttacker, iVictim, iLineWidth, iDamage, iHitPlace)
{

	// Make sure we set this user as hit, otherwise we'll hit him again
	p_data_b[iVictim][PB_PLASMAHIT] = true;
	WC3_Damage(iVictim, iAttacker, iDamage, CSW_PLASMA_FIELD, iHitPlace);

	// Create the lightning
	Create_TE_BEAMENTS( iAttacker, iVictim, g_iSprites[SPR_LIGHTNING], 0, 15, 10, iLineWidth, 10, 255, 255, 255, 255, 0 );

	// Get the target's origin
	new vOrigin[3]
	get_user_origin(iVictim, vOrigin);

	// Create an elight on the target
	Create_TE_ELIGHT(iVictim, vOrigin, 100, 255, 255, 255, 10, 0);

	// Play the lightning sound
	emit_sound(iAttacker, CHAN_STATIC, g_szSounds[SOUND_PLASMA_FIELD], 1.0, ATTN_NORM, 0, PITCH_NORM);

	return;
}