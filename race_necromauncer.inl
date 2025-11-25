#define LINE_WITH					80 // Width

// Skill resurrection 

public revive_menu(id) {
	if (g_F_counter[id] < 1) {
		new title_msg[100];
		formatex(title_msg, charsmax(title_msg), "\rRaise Deads Menu")
			new menu = menu_create(title_msg, "meniu_res")
			new players[32], pnum, tempid;
		new szName[32], szTempid[10];
		get_players(players, pnum);

		for (new i; i < pnum; i++) {
			tempid = players[i]

				if (is_user_alive(tempid)) {
					WC3_StatusText(id, 0, "You can't use the menu right now.");
					ChatColor(tempid, "!g* [!t Necromancer!g ] You can't use the menu right now.");
				}

			if (!is_user_alive(tempid) && is_user_alive(id)) {
				get_user_name(tempid, szName, 31)
					num_to_str(tempid, szTempid, 9)
					if (get_user_team(id) == get_user_team(tempid)) {
						menu_additem(menu, szName, szTempid, 0)
							g_F_counter[id]++
					}
			}
		}

		menu_display(id, menu, 0)

	}

	return PLUGIN_HANDLED

}

public meniu_res(idUser, menu, item) {
	if (item == MENU_EXIT) {
		menu_destroy(menu)
			return PLUGIN_HANDLED
	}

	new data[6], iName[64], playername[33], playername2[33]
		new access, callback
		menu_item_getinfo(menu, item, access, data, 5, iName, 63, callback)

		new tempid = str_to_num(data)
		cs_get_user_team(tempid)

		get_user_name(idUser, playername, 32)
		get_user_name(tempid, playername2, 32)

		static iSkillLevel;

	iSkillLevel = SM_GetSkillLevel(idUser, SKILL_UNHOLY_RESURRECTION);
	if (iSkillLevel > 0) {
		if (!is_user_alive(tempid) && random_float(0.0, 1.0) <= p_unholy_resurrection[iSkillLevel - 1]) {
			// resurrects Player
			ExecuteHam(Ham_CS_RoundRespawn, tempid);

			// Play music resurrection from reviver
			emit_sound(idUser, CHAN_STATIC, g_szSounds[SOUND_RESPAWN], 1.0, ATTN_NORM, 0, PITCH_NORM);

			// Play music resurrection have resurrected Player
			emit_sound(0, CHAN_STATIC, g_szSounds[SOUND_RESPAWNED], 1.0, ATTN_NORM, 0, PITCH_NORM);

			new iNewMoney = SHARED_GetUserMoney(idUser) + 450;
			SHARED_SetUserMoney(idUser, iNewMoney);

			new szMessage[256];
			format(szMessage, sizeof(szMessage) - 1, "You have been added money in the amount of 450$.");
			ChatColor(tempid, "!g* [!t Necromancer!g ] You have been added money in the amount of 450$.");

			client_print(idUser, print_chat, szMessage);

			new iStoledMoney = SHARED_GetUserMoney(tempid) - 450;
			SHARED_SetUserMoney(tempid, iStoledMoney);

			format(szMessage, sizeof(szMessage) - 1, "You were seized money in the amount of 450$.");
			ChatColor(tempid, "!g* [!t Necromancer!g ] You were seized money in the amount of 450$.");
			client_print(tempid, print_chat, szMessage);

		}
		else {
			if (!is_user_alive(tempid) && random_float(0.0, 1.0) > p_unholy_resurrection[iSkillLevel - 1]) // More (float), actions are performed
			{
				new szMessage[256];
				format(szMessage, sizeof(szMessage) - 1, "You failed to ressurect the player!");
				ChatColor(tempid, "!g* [!t Necromancer!g ] You failed to ressurect the player!");
				client_print(idUser, print_chat, szMessage);
			}
		}
	}

	menu_destroy(menu)
		return PLUGIN_HANDLED
}

NM_ULT_Brain_Sap(iCaster, iTarget) 
{
	emit_sound(iTarget, CHAN_STATIC, g_szSounds[SOUND_TELEKINESIS], 1.0, ATTN_NORM, 0, PITCH_NORM);

	Create_ScreenFade(iTarget, 4, (1 << 10), (1 << 12), 0, 0, 0, 100);

	new parm[1];
	parm[0] = iTarget;

	set_pev(iTarget, pev_velocity, { 0.0, 0.0, 400.0 });
	set_user_gravity(iTarget, 0.1);
	set_task(get_pcvar_float(CVAR_wc3_necro_lift_time), "move_enemy2", TASK_LEAP + iTarget, parm, 1);

	ULT_ResetCooldown(iCaster, get_pcvar_num(CVAR_wc3_ult_delay));
}

public move_enemy2(parm[])
{
	new iTarget = parm[0];

	if (!is_user_alive(iTarget))
		return;

	set_pev(iTarget, pev_velocity, { 0.0, 0.0, 0.0 });
	set_task(3.0, "move_enemy3", TASK_LEAP + iTarget, parm, 1);
}

public move_enemy3(parm[])
{
	if (!is_user_alive(parm[0]))
		return;

	set_user_gravity(parm[0], 1.0);
}

//Skill level 1 - The wave of life (Heling Wave)
// Helper function to start the healing process
public NM_BlackMana(idUser) {
	if (task_exists(idUser + TASK_BLACK_MANA) == 0) {
		_MN_BlackMana(idUser);
	}
}

// We don't need to ever actually "turn this off" since this task will take care of itself
public _MN_BlackMana(idUser) {
	if (idUser >= TASK_BLACK_MANA) {
		idUser -= TASK_BLACK_MANA;
	}

	// User is no longer connected
	if (!p_data_b[idUser][PB_ISCONNECTED]) {
		return;
	}

	static iSkillLevel;
	iSkillLevel = SM_GetSkillLevel(idUser, SKILL_BLACK_MANA);

	// User doesn't have this skill, so lets return
	//  - Also return if this was called twice
	if (iSkillLevel <= 0) return;

	// Continue healing...
	if (is_user_alive(idUser)) {
		set_task(p_black_mana[iSkillLevel - 1], "_MN_BlackMana", TASK_BLACK_MANA + idUser);
	}

	// Prevent healing if this player is hexed
	if (p_data_b[idUser][PB_HEXED]) {
		return;
	}

	new iMaxMoney = 16000;

	if (cs_get_user_money(idUser) + 50 <= iMaxMoney) {
		cs_set_user_money(idUser, cs_get_user_money(idUser) + get_pcvar_num(CVAR_wc3_necro_mana_ammount));
	}

	return;
}

NM_SkillsOffensive(iAttacker, iVictim, iHitPlace)
{

	static iSkillLevel;

	// Bone Crush
	iSkillLevel = SM_GetSkillLevel(iAttacker, SKILL_COLDSTRIKE);
	if (iSkillLevel > 0)
	{

		if (random_float(0.0, 1.0) <= p_cold_strike[iSkillLevel - 1])
		{

			new vVictimOrigin[3], vAttackerOrigin[3]
			get_user_origin(iVictim, vVictimOrigin);
			get_user_origin(iAttacker, vAttackerOrigin);

			// Create the Bone Crush effect
			Create_TE_SPRITETRAIL(vVictimOrigin, vVictimOrigin, g_iSprites[SPR_ROOT], random_num(15, 25), random_num(10, 20), 1, 20, 10);

			// Emit the shadow strike sound
			emit_sound(iVictim, CHAN_STATIC, g_szSounds[SOUND_ROOTS], 1.0, ATTN_NORM, 0, PITCH_NORM);

			// Fade Screen Red
			Create_ScreenFade(iVictim, (1 << 10), (1 << 10), (1 << 12), 255, 0, 0, 50);

			// slow the enemy
			if (!SHARED_IsPlayerSlowed(iVictim)) {
				SHARED_GlowShell(iVictim, 255, 0, 0, 1.0, 10);
				p_data_b[iVictim][PB_STUNNED] = true;
				SHARED_SetSpeed(iVictim);
				set_task(get_pcvar_float(CVAR_wc3_necro_crush_slow), "SHARED_ResetMaxSpeed", TASK_RESETSPEED + iVictim);
			}

			// Damage the user
			WC3_Damage(iVictim, iAttacker, get_pcvar_num(CVAR_wc3_necro_crush_dmg), CSW_COLDSTRIKE, iHitPlace);
		}

		else if (get_pcvar_num(CVAR_wc3_psychostats))
		{
			new WEAPON = CSW_COLDSTRIKE - CSW_WAR3_MIN;

			iStatsShots[iAttacker][WEAPON]++;
		}
	}
}

public flashbang_explode(greindex) {
	if (!pev_valid(greindex)) return

		// get origin of explosion
		new Float: origin[3]
		pev(greindex, pev_origin, origin)

		// get color
		new Red,
		Green,
		Blue;
	Red = 20;
	Green = 70;
	Blue = 120;

	message_begin(MSG_BROADCAST, SVC_TEMPENTITY)
		write_byte(TE_DLIGHT) // 27
		write_coord(floatround(origin[0])) // x
		write_coord(floatround(origin[1])) // y
		write_coord(floatround(origin[2])) // z
		write_byte(50) // radius
		write_byte(Red) // Red
		write_byte(Green) // Green
		write_byte(Blue) // Blue
		write_byte(8) // life
		write_byte(60) // decay rate
		message_end()
}