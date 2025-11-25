// Legion Comander
// *RaZz*
//
// Skill 1 - Press the Attack (Sansa sa dea DMG dublu)
// Skill 2 - Overwhelming Odds (Viteza %)
// Skill 3 - Moment of Courage (Sansa sa dea root 3 secunde la atacator)
// Ultimate - Duel (Drop la toate itemele adversarului)
// Ability = Leap (Pentru 3 secunde gravitatia redusa)
// --------------------------------------------------------------------
new g_MI_LeapsGiven[33];

//---------------------------------------------------------------------

// Press the Attack
MI_SkillsOffensive(iAttacker, iVictim, iWeapon, iDamage, iHitPlace)
{
	static iSkillLevel;
	iSkillLevel = SM_GetSkillLevel(iAttacker, SKILL_DOUBLEDMG);
	if (iSkillLevel > 0)
	{
		if (random_float(0.0, 1.0) <= p_doubledmg[iSkillLevel - 1])
		{
			// Dubleaza DMG-ul
			new DmgDuble = floatround(float(iDamage) * 2);
			// Produce DMG
			WC3_Damage(iVictim, iAttacker, DmgDuble, iWeapon, iHitPlace);
			// Lumineaza Tinta Lovita
			SHARED_GlowShell(iVictim, floatround(float(DmgDuble) * 10), 0, 0, 1.0, 10);
			// Screenfade la user
			Create_ScreenFade(iVictim, (1 << 10), (1 << 10), (1 << 12), 0, 255, 255, g_GlowLevel[iVictim][0]);
			// Sunet
			emit_sound(iVictim, CHAN_STATIC, g_szSounds[SOUND_CRIT], 1.0, ATTN_NORM, 0, PITCH_NORM);
		}
	}

}

// Moment of Courage
MI_SkillsDefensive(iAttacker, iVictim, iHitPlace)
{
	static iSkillLevel;

	// Fire Armor - dmg + imobilizare
	iSkillLevel = SM_GetSkillLevel(iVictim, SKILL_BOUNTY);
	if (iSkillLevel > 0 && is_user_alive(iAttacker))
	{
		static iFireArmorDmg;
		iFireArmorDmg = get_pcvar_num(CVAR_wc3_legion_courage_dmg);
		if (random_float(0.0, 1.0) <= p_bounty[iSkillLevel-1])
		{
			MI_DEF_Walled(iVictim, iAttacker);
			// Damage the user
			WC3_Damage(iAttacker, iVictim, iFireArmorDmg, CSW_THORNS, iHitPlace);
			// Make the user glow!
			SHARED_Glow(iVictim, 255, 0, 0, 150);
			// Create a screen fade
			Create_ScreenFade(iVictim, (1 << 10), (1 << 10), (1 << 12), 0, 0, 200, 100);
			Create_ScreenFade(iAttacker, (1 << 10), (1 << 10), (1 << 12), 200, 0, 0, 100);
			// Sunet
			emit_sound(iVictim, CHAN_STATIC, g_szSounds[SOUND_DOUBLEDMG], 1.0, ATTN_NORM, 0, PITCH_NORM);
			emit_sound(iAttacker, CHAN_STATIC, g_szSounds[SOUND_RETALIATION], 1.0, ATTN_NORM, 0, PITCH_NORM);
		}
	}
}

public MI_LeapCharges(id)
{
	static iSkillLevel;
	iSkillLevel = SM_GetSkillLevel(id, SKILL_HASTE);
	if (iSkillLevel > 0)
	{
		// Verifica dak are Leapuri valabile
		while (g_MI_LeapsGiven[id] < p_leaps[iSkillLevel-1])
		{
			p_data[id][P_LEAPSCOUNT]++;
			// Adauga Leapuri
			g_MI_LeapsGiven[id]++;
		}
	}
	else
	{
		// Daca nu are in Leap
		p_data[id][P_LEAPSCOUNT] = 0;
	}
}

// Leap Script
public MI_Leap(id) 
{
	// Verifica dak userul este in Hex
	if (p_data_b[id][PB_HEXED])
	{
		WC3_StatusText(id, 0, "%L", id, "HEX_NO_ABILITY");
	}

	// User este viu, putem folosi Leap
	else if (is_user_alive(id) && SM_GetSkillLevel(id, SKILL_HASTE) > 0 && p_data[id][P_LEAPSCOUNT] > 0)
	{
		// Lumineaza Ecranul
		Create_ScreenFade(id, (3 << 10), (3 << 10), (3 << 12), 255, 255, 255, 100);
		// Casteaza Leapul
		new parm[1];
		parm[0] = id;
		// Creeaza Bara de Cast
		Create_BarTime(id, 3, 0);
		// Seteaza Gravitatia
		set_user_gravity(id, 0.3);
		// Urmatoru task
		set_task(3.0, "aterizeaza", TASK_DWARPUSH + id, parm, 1);
		// Scade numarul de Leaps
		p_data[id][P_LEAPSCOUNT]--;
		// Notifica
		WC3_StatusText(id, 0, "%L", id, "MIRANA_LEAP", p_data[id][P_LEAPSCOUNT]);
		ChatColor(id, "!g* [!t Mirana!g ] Leap Boost used, you have 3 seconds reduced gravity.");
		// Sunet
		emit_sound(id, CHAN_STATIC, g_szSounds[SOUND_MONEY], 1.0, ATTN_NORM, 0, PITCH_NORM);
	}
}

public aterizeaza(parm[])
{
	new iTarget = parm[0];
	if (!is_user_alive(iTarget))
		return;
	// Seteaza Gravitatia
	set_user_gravity(parm[0], 1.0);
}

// Stun Script
public MI_DEF_Walled(iCaster, iEnemy)
{

	// Follow the user until they stop moving...
	Create_TE_BEAMFOLLOW(iEnemy, g_iSprites[SPR_TRAIL], 10, 5, 255, 255, 255, 255);

	// User is now stunned so we can't do any other stun abilities
	p_data_b[iEnemy][PB_STUNNED] = true;

	// Set the speed of the enemy (this will auto-stun them)
	SHARED_SetSpeed(iEnemy);

	// Start waiting for the user to stop...
	new parm[4];
	parm[0] = iEnemy;
	parm[1] = 0;
	parm[2] = 0;
	parm[3] = 0;
	_MI_DEF_WallWait(parm);
}

public _MI_DEF_WallWait(parm[4])
{

	new id = parm[0];

	if (!p_data_b[id][PB_ISCONNECTED])
	{
		return;
	}

	new vOrigin[3];
	get_user_origin(id, vOrigin);

	// Checking to see if the user has actually stopped yet?
	if (vOrigin[0] == parm[1] && vOrigin[1] == parm[2] && vOrigin[2] == parm[3])
	{
		SHARED_SetSpeed(id);

		// Reset the user's speed in ENTANGLE_TIME amount of time
		set_task(get_pcvar_float(CVAR_wc3_legion_courage_hold), "SHARED_ResetMaxSpeed", TASK_RESETSPEED + id);

		// Entangle the user
		MI_DEF_WallEffect(id)
	}

	// If not lets run another check in 0.1 seconds
	else
	{
		parm[1] = vOrigin[0];
		parm[2] = vOrigin[1];
		parm[3] = vOrigin[2];

		set_task(0.1, "_MI_DEF_WallWait", TASK_WALLWAIT + id, parm, 4);
	}
	return;
}

public MI_DEF_WallEffect(id)
{

	// Ia Locatia
	new vOrigin[3];
	get_user_origin(id, vOrigin);

	// Sunet
	emit_sound(id, CHAN_STATIC, g_szSounds[SOUND_ENTANGLING], 1.0, ATTN_NORM, 0, PITCH_NORM);

	new iStart[3], iEnd[3], iHeight;
	new iRadius = 15, iCounter = 0;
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

		iHeight = 2 * iCounter;

		while (iHeight > -40)
		{

			iStart[0] = vOrigin[0] + x1;
			iStart[1] = vOrigin[1] + y1;
			iStart[2] = vOrigin[2] + iHeight;
			iEnd[0] = vOrigin[0] + x2;
			iEnd[1] = vOrigin[1] + y2;
			iEnd[2] = vOrigin[2] + iHeight + 2;

			Create_TE_BEAMPOINTS(iStart, iEnd, g_iSprites[SPR_WALL], 0, 10, (floatround(get_pcvar_float(CVAR_wc3_legion_courage_hold)) * 10), 30, 1, 255, 0, 0, 255, 3);

			iHeight -= 16;
		}
	}

	return;
}

// Ultimate Duel
public MI_ULT_Duel(id, victim)
{
	new Float:velocity[3]
	entity_get_vector(victim, EV_VEC_velocity, velocity)
	velocity[2] = velocity[2] + 125;
	// Give em an upwards Jolt
	entity_set_vector(victim, EV_VEC_velocity, velocity)
	new iweapons[32], inum, weapname[24]
	get_user_weapons(victim, iweapons, inum)

	for (new a = 0; a < inum; a++)
	{
		//Exceptii
		if (iweapons[a] == CSW_C4 || iweapons[a] == CSW_KNIFE || iweapons[a] == CSW_HEGRENADE || iweapons[a] == CSW_SMOKEGRENADE || iweapons[a] == CSW_FLASHBANG)
		{
			continue
		}
		// Citeste Arma
		get_weaponname(iweapons[a], weapname, 23)
		// Arunca arma adversarului
		engclient_cmd(victim, "drop", weapname)
		// Adauga arma in inventar
		give_item(id, weapname);
	}

	new iCurrent = -1
	new Float:weapvel[3]

	while ((iCurrent = find_ent_by_tname(iCurrent, "weaponbox")) > 0)
	{
		if (entity_get_edict(iCurrent, EV_ENT_owner) != victim) continue
		entity_get_vector(iCurrent, EV_VEC_velocity, weapvel)
		if (weapvel[0] == 0.0 && weapvel[1] == 0.0 && weapvel[2] == 0.0) continue
		EF_RemoveEntity(iCurrent)
	}
	// Forteaza Playeru pe Cutit
	engclient_cmd(victim, "weapon_knife")
	// Sunet
	emit_sound(victim, CHAN_STATIC, g_szSounds[SOUND_STEAL], 1.0, ATTN_NORM, 0, PITCH_NORM);
	// Mesaj in Chat
	ChatColor(victim, "!g* [!t Legion Comander!g ] You have been challenged to a Duel! Dropping all Weapons.");
	// Animatie vizuala
	lightning_effect(id, victim, 10)		
}

// Ulti Anim
lightning_effect(id, targetid, linewidth)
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