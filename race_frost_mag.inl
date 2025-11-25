/*
*	Race: Frost Mage Functions
*/

// ****************************************
// Frost Mage Blizzard Ultimate
// ****************************************
public FM_ULT_Blizzard( iCaster, iTarget, iBodyPart )
{
	emit_sound(iCaster, CHAN_STATIC, g_szSounds[SOUND_BLIZZARD], 0.5, ATTN_NORM, 0, PITCH_NORM );

	new vOrigin[3];
	get_user_origin( iTarget, vOrigin );

	new ptStartBlizzard[3], ptEndBlizzard[3];
	ptStartBlizzard[0] = vOrigin[0];
	ptStartBlizzard[1] = vOrigin[1];
	ptStartBlizzard[2] = vOrigin[2] + 600;
	ptEndBlizzard[0] = vOrigin[0];
	ptEndBlizzard[1] = vOrigin[1];
	ptEndBlizzard[2] = vOrigin[2] - 600;

	new ptStartIceBolt[3], ptEndIceBolt[3];
	ptStartIceBolt[0] = vOrigin[0];
	ptStartIceBolt[1] = vOrigin[1];
	ptStartIceBolt[2] = vOrigin[2] + 100;
	ptEndIceBolt[0] = vOrigin[0];
	ptEndIceBolt[1] = vOrigin[1];
	ptEndIceBolt[2] = vOrigin[2] + 50;

	new vVictimOrigin[3];
	get_user_origin(iTarget, vVictimOrigin);

	WC3_Damage(iTarget, iCaster, get_pcvar_num(CVAR_wc3_frost_ult_dmg), CSW_BLIZZARD, iBodyPart );

	//Create_TE_BEAMPOINTS(ptStartBlizzard, ptEndBlizzard, g_iSprites[SPR_BLUE_LIGHTNING],0, 0, 15, 255, 0, 255, 255, 255, 255, 0);
	Create_TE_SPRITE(vOrigin, g_iSprites[SPR_BLIZZARD], 40, 255);
	for(new i = 1; i < 6; i++) 
	Create_TE_SPRITETRAIL(ptStartIceBolt, ptEndIceBolt, g_iSprites[SPR_BLIZZARD],30, random_num(25,35), 1, random_num(30,45), 25 )

	new team = get_user_team( iTarget );
	new arrPlayers[32], iNumPlayers, vClosestTargetOrigin[3];
	get_players(arrPlayers, iNumPlayers, "a");

	for(new i = 0; i < iNumPlayers; i++ )
	{
		if ( is_user_alive( arrPlayers[i] ) )
		{
			if (arrPlayers[i] != iTarget)
			{
				if ( get_user_team( arrPlayers[i] ) == team )
				{
					get_user_origin( arrPlayers[i], vClosestTargetOrigin );

					if ( get_distance( vOrigin, vClosestTargetOrigin ) <= get_pcvar_num(CVAR_wc3_frost_ult_radius))
					{
						WC3_Damage( arrPlayers[i],iCaster, get_pcvar_num(CVAR_wc3_frost_ult_dmgs), CSW_BLIZZARD, 0 );
											
						emit_sound(iTarget, CHAN_STATIC, g_szSounds[SOUND_BLIZZARD], 0.5, ATTN_NORM, 0, PITCH_NORM );
					}
				}
			}
		}
	}
	
	return PLUGIN_HANDLED;
}

FM_SkillsOffensive( iAttacker, iVictim, iHitPlace )
{
	if ( !p_data_b[iVictim][PB_ISCONNECTED] || !p_data_b[iAttacker][PB_ISCONNECTED] )
		return;
	// Ice Splinters
	static iSkillLevel;
	iSkillLevel = SM_GetSkillLevel( iAttacker, SKILL_FROST_MAGE_ICE_SPLINTERS );
	if ( iSkillLevel > 0 && p_data_b[iAttacker][PB_ISFROZENSKILL] == false
		&& ((get_user_team( iAttacker ) != get_user_team( iVictim ))))
	{
		if ( random_float(0.0, 1.0 ) <= p_ice_splinters[iSkillLevel-1] )
		{
			new vVictimOrigin[3], vAttackerorigin[3];
			get_user_origin( iVictim, vVictimOrigin );
			get_user_origin( iAttacker, vAttackerorigin );
						
			//Create_TE_SPRITETRAIL( vAttackerorigin, vVictimOrigin, g_iSprites[SPR_ICE_SPLINTERS], iSkillLevel, 15, 1, 2, 6 );
			Create_TE_SPRITETRAIL(vAttackerorigin, vVictimOrigin, g_iSprites[SPR_ICE_SPLINTERS], random_num(20, 40), random_num(10,20), 1, random_num(30,60), 40 )
			
			emit_sound( iAttacker, CHAN_STATIC, g_szSounds[SOUND_ICE_SPLINTERS], 1.0, ATTN_NORM, 0, PITCH_NORM );
			emit_sound( iVictim, CHAN_STATIC, g_szSounds[SOUND_ICE_SPLINTERS], 1.0, ATTN_NORM, 0, PITCH_NORM );


			WC3_Damage( iVictim, iAttacker, get_pcvar_num(CVAR_wc3_frost_ice_splint), CSW_ICE_SPLINTERS, iHitPlace );
		}
		else if ( get_pcvar_num( CVAR_wc3_psychostats ) )
		{
			new WEAPON = CSW_ICE_SPLINTERS - CSW_WAR3_MIN;

			iStatsShots[iAttacker][WEAPON]++;
		}
	}

	// Ice Arrow
	iSkillLevel = SM_GetSkillLevel(iAttacker, SKILL_FROST_MAGE_ICE_ARROW);
	if (iSkillLevel > 0)
	{
		if (random_float(0.0, 1.0) <= p_ice_arrow[iSkillLevel - 1])
		{
			WC3_Damage(iVictim, iAttacker, get_pcvar_num(CVAR_wc3_frost_ice_bolt), CSW_ICE_BOLT, iHitPlace);
			new id = iAttacker;
			Ice_Arrow(id);
		}
	}
		
}

FM_SkillsDefensive(iAttacker, iVictim)
{
	static iSkillLevel;

	// Cone of Cold
	iSkillLevel = SM_GetSkillLevel(iAttacker, SKILL_FROST_MAGE_CONE_OF_COLD);
	if (iSkillLevel > 0 && p_data_b[iAttacker][PB_ISFROZENSKILL] == false
		&& ((get_user_team(iAttacker) != get_user_team(iVictim))))
	{
		if (random_float(0.0, 1.0) <= p_cone_cold[iSkillLevel - 1])
		{
			if (task_exists(TASK_FROZEN_SKILL + iVictim) == 0)
			{
				//client_print(0,print_chat,"SKILL_FROST_MAGE_CONE_OF_COLD");

				new vVictimOrigin[3], vAxisOrigin[3];
				get_user_origin(iVictim, vVictimOrigin);

				vAxisOrigin[2] += vVictimOrigin[2] + 100;
				Create_TE_BEAMCYLINDER(vVictimOrigin, vVictimOrigin, vAxisOrigin, g_iSprites[SPR_SHOCKWAVE], 0, 0, 4, 60, 0, 41, 138, 255, 200, 0);

				p_data_b[iVictim][PB_ISFROZENSKILL] = true;

				set_task(get_pcvar_float(CVAR_wc3_frost_cone_freeze), "fRemoveFrozenSkill", TASK_FROZEN_SKILL + iVictim);

				emit_sound(iAttacker, CHAN_STATIC, g_szSounds[SOUND_COLD_CONE_S], 1.0, ATTN_NORM, 0, PITCH_NORM);
				emit_sound(iVictim, CHAN_STATIC, g_szSounds[SOUND_COLD_CONE_S], 1.0, ATTN_NORM, 0, PITCH_NORM);
			}

		}

	}
}

public Ice_Arrow(id) {
	static Victim, iBody, iEndOrigin[3], iBeamOrigin[3];
	get_user_origin(id, iBeamOrigin, 3);
	get_user_origin(id, iEndOrigin, 3);
	message_begin(MSG_BROADCAST, SVC_TEMPENTITY);
	write_byte(TE_BEAMENTPOINT);
	write_short(id | 0x1000);
	write_coord(iBeamOrigin[0]);	// Start X
	write_coord(iBeamOrigin[1]);	// Start Y
	write_coord(iBeamOrigin[2]);	// Start Z
	write_short(g_iSprites[SPR_ICE_ARROW_TRAIL]);	// Sprite
	write_byte(1);      		// Start frame				
	write_byte(2);     		// Frame rate					
	write_byte(5);			// Life
	write_byte(20);   		// Line width				
	write_byte(0);    		// Noise
	write_byte(51); 			// Red
	write_byte(205);		// Green
	write_byte(255);			// Blue
	write_byte(150);     		// Brightness					
	write_byte(25);      		// Scroll speed					
	message_end();

	message_begin(MSG_BROADCAST, SVC_TEMPENTITY);
	write_byte(3);
	write_coord(iEndOrigin[0]);
	write_coord(iEndOrigin[1]);
	write_coord(iEndOrigin[2]);
	write_short(g_iSprites[SPR_ICE_EXPLODE]);
	write_byte(10);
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
		if (pev(Victim, pev_health) > get_pcvar_num(CVAR_wc3_frost_ice_bolt) && is_user_alive(Victim) && get_user_team(Victim) != get_user_team(id)) {
			Create_ScreenFade(Victim, (1 << 10), (1 << 10), (1 << 12), 51, 205, 255, 100);
			SHARED_GlowShell(Victim, 51, 204, 255, 1.0, 50);
		}
		else if (pev(Victim, pev_health) <= get_pcvar_num(CVAR_wc3_frost_ice_bolt) && is_user_alive(Victim) && get_user_team(Victim) != get_user_team(id)) {
			death_msg(id, Victim, 1, "Energy");
		}
	}
	else if (is_valid_ent(Victim) && get_user_team(id) != pev(Victim, pev_team)) {
		emit_sound(id, CHAN_STATIC, g_szSounds[SOUND_ICE_ARROW_MISSILE], 1.0, ATTN_NORM, 0, PITCH_NORM);
	}

}

public fRemoveFrozenSkill( idUser )
{
	if ( idUser >= TASK_FROZEN_SKILL )
		idUser -= TASK_FROZEN_SKILL;

	if ( !p_data_b[idUser][PB_ISCONNECTED] )
		return;

	//client_print(0,print_chat,"fRemoveFrozenSkill");

	p_data_b[idUser][PB_ISFROZENSKILL] = false;

	emit_sound(idUser, CHAN_STATIC, g_szSounds[SOUND_COLD_CONE_E], 1.0, ATTN_NORM, 0, PITCH_NORM );

	return;
}

stock death_msg(Killer, Victim, ScoreBoard, const Weapon[]) {
	// Block death msg
	set_msg_block(get_user_msgid("DeathMsg"), BLOCK_SET);
	ExecuteHamB(Ham_Killed, Victim, Killer, 2);
	set_msg_block(get_user_msgid("DeathMsg"), BLOCK_NOT);

	// Death
	make_deathmsg(Killer, Victim, 0, Weapon);
	cs_set_user_money(Killer, cs_get_user_money(Killer) + 300);

	// Update score board
	if (ScoreBoard) {
		message_begin(MSG_BROADCAST, get_user_msgid("ScoreInfo"));
		write_byte(Killer); // id
		write_short(pev(Killer, pev_frags)); // frags
		write_short(cs_get_user_deaths(Killer)); // deaths
		write_short(0); // class?
		write_short(get_user_team(Killer)); // team
		message_end();

		message_begin(MSG_BROADCAST, get_user_msgid("ScoreInfo"));
		write_byte(Victim); // id
		write_short(pev(Victim, pev_frags)); // frags
		write_short(cs_get_user_deaths(Victim)); // deaths
		write_short(0); // class?
		write_short(get_user_team(Victim)); // team
		message_end();
	}
}