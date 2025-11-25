//*********************************
// Luna Moonfang - The Moon Rider *
//     SKILL FUNCTION             *
//*********************************

//Lucent Beam
LM_SkillsOffensive( iAttacker, iVictim, iWeapon, iDamage, iHitPlace )
{
	static iSkillLevel;

	// Lucent Beam
	iSkillLevel = SM_GetSkillLevel( iAttacker, SKILL_LUCENT );
	if ( iSkillLevel > 0 )
	{		
		if ( random_float( 0.0, 1.0 ) <= get_pcvar_float(CVAR_wc3_luna_beam_chance))
		{
			new iSkillLevel = SM_GetSkillLevel( iAttacker, SKILL_LUCENT );
			
			new iBonusDamage = floatround( float( iDamage ) * p_lucent[iSkillLevel-1] );
			
			// Damage our victim
			WC3_Damage( iVictim, iAttacker, iBonusDamage, iWeapon, iHitPlace );
			
			// Make the user glow
			SHARED_Glow( iVictim, iBonusDamage, 0, 0, 100 );
			
			// Lets make a screenfade
			Create_ScreenFade( iVictim, (1<<10), (1<<10), (1<<12), 0, 255, 255, g_GlowLevel[iVictim][0] );
		  
		}
	}
	
	// Moon Glaive
	iSkillLevel = SM_GetSkillLevel( iAttacker, SKILL_MOON );
	if ( iSkillLevel > 0 )
	{
		new iCleaveDamage = floatround(float(iDamage) * p_moon[iSkillLevel-1]);		
		new players[32], numberofplayers;
		get_players( players, numberofplayers, "a" );
		new i, iTargetID, vTargetOrigin[3], iDistance, vOrigin[3], vPosition[3],vPosition2[3];
		new iTeam = get_user_team( iVictim );
		get_user_origin( iVictim, vOrigin );
	
		vPosition[0] = vOrigin[0];
		vPosition[1] = vOrigin[1];
		vPosition[2] = vOrigin[2] + 50;
	
		Create_TE_BEAMCYLINDER( vOrigin, vOrigin, vPosition, g_iSprites[SPR_SHOCKWAVE], 0, 0, 6, 30, 0, 0, 0, 255, 255, 0 );
	
		// Check all players and see if they should be damaged
		for ( i = 0; i < numberofplayers; i++ )
		{
			iTargetID = players[i];
	
			// Get origin of target
			get_user_origin( iTargetID, vTargetOrigin );
			// Get distance in b/t target and caster
			iDistance = get_distance( vOrigin, vTargetOrigin );
	
			if ( iDistance < get_pcvar_num(CVAR_wc3_luna_moon_glaive) && iTeam == get_user_team( iTargetID ))
			{
				vPosition2[0] = vTargetOrigin[0];
				vPosition2[1] = vTargetOrigin[1];
				vPosition2[2] = vTargetOrigin[2] + 50;
	
				Create_TE_BEAMCYLINDER( vTargetOrigin, vTargetOrigin, vPosition2, g_iSprites[SPR_SHOCKWAVE], 0, 0, 6, 30, 0, 0, 0, 255, 255, 0 );
				// Damage them!!!!
				WC3_Damage( iTargetID, iAttacker, iCleaveDamage, CSW_SUICIDE, -1 );
				// Lets shake up their screen a bit
				Create_ScreenShake( iTargetID, (1<<14), (1<<13), (1<<14) );
			}	
		}
	}
}

//LUNAR BLESING
LM_SkillsDefensive( iVictim, iDamage )
{
	static iSkillLevel;
	
	// LUNAR BLESING
	iSkillLevel = SM_GetSkillLevel( iVictim, SKILL_BLESS );
	if ( iSkillLevel > 0 )
	{
		new iBonusHealth = floatround( float( iDamage ) * p_bless[iSkillLevel-1] );	
		new players[32], numberofplayers, targetid, targetorigin[3], origin[3];
		new iTeam = get_user_team( iVictim );

		get_user_origin( iVictim, origin );
		get_players( players, numberofplayers, "a" );
	
		// Loop through each player and check to see if one is close enough to be healed
		for ( new i = 0; i < numberofplayers; i++ )
		{
			targetid = players[i];
		
			// User is on the caster's team
			if ( p_data_b[targetid][PB_ISCONNECTED] && get_user_team( targetid ) == iTeam )
			{
				get_user_origin( targetid, targetorigin );
			
				// User is close enough
				if ( get_distance(origin, targetorigin) < get_pcvar_num(CVAR_wc3_luna_lunar_bless))
				{
					get_user_origin( targetid, origin )
					if ( is_user_alive ( targetid ) && is_user_connected ( targetid ))
					{
						// User needs health
						if ( get_user_health( targetid ) + iBonusHealth <= get_user_maxhealth( targetid ) )
						{
							set_user_health( targetid, get_user_health( targetid ) + iBonusHealth );
							//ChatColor( targetid,"!g* [!t %s!g ] You received a !thealth bonus %d!g thanks to a!t Moon Rider!g !",g_MODclient,iBonusHealth);
						}
						else 
						{ 
						set_user_health( targetid, get_user_maxhealth( targetid ) ) ;
						}	
						SHARED_GlowShell(targetid, 137, 137, 137, 1.5, 100);
					}	
				}
			}
		}		
	}
}

public LM_ULT_ECLIPSE( iCaster, iTarget, iBodyPart )
{
	emit_sound(iCaster, CHAN_STATIC, g_szSounds[SOUND_ECLIPSE], 0.5, ATTN_NORM, 0, PITCH_NORM );

	new vOrigin[3];
	get_user_origin( iTarget, vOrigin );

	new ptStartEclipse[3], ptEndEclipse[3];
	ptStartEclipse[0] = vOrigin[0];
	ptStartEclipse[1] = vOrigin[1];
	ptStartEclipse[2] = vOrigin[2] + 600;
	ptEndEclipse[0] = vOrigin[0];
	ptEndEclipse[1] = vOrigin[1];
	ptEndEclipse[2] = vOrigin[2] - 600;

	new ptStartEclipseBolt[3], ptEndEclipseBolt[3];
	ptStartEclipseBolt[0] = vOrigin[0];
	ptStartEclipseBolt[1] = vOrigin[1];
	ptStartEclipseBolt[2] = vOrigin[2] + 100;
	ptEndEclipseBolt[0] = vOrigin[0];
	ptEndEclipseBolt[1] = vOrigin[1];
	ptEndEclipseBolt[2] = vOrigin[2] + 50;

	WC3_Damage(iTarget, iCaster, get_pcvar_num(CVAR_wc3_luna_eclipse_dmg), CSW_ECLIPSE, iBodyPart );
	Create_TE_SPRITE(ptEndEclipseBolt, g_iSprites[SPR_ECLIPSE_BOLT], 5, 255)
	//Create_TE_BEAMPOINTS(ptStartEclipse, ptStartEclipse, g_iSprites[SPR_ECLIPSE_BOLT],0, 0, 15, 255, 0, 255, 255, 0, 255, 255);

	for(new i = 1; i < 6; i++) 
	Create_TE_SPRITETRAIL(ptStartEclipseBolt, ptEndEclipseBolt, g_iSprites[SPR_ECLIPSE],50, random_num(27,30), 1, random_num(30,70), 40 )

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

					if ( get_distance( vOrigin, vClosestTargetOrigin ) <= get_pcvar_num(CVAR_wc3_luna_eclipse_rad))
					{
						WC3_Damage( arrPlayers[i],iCaster, get_pcvar_num(CVAR_wc3_luna_eclipse_dmgs), CSW_ECLIPSE, 0 );
											
						emit_sound(iTarget, CHAN_STATIC, g_szSounds[SOUND_ECLIPSE], 0.5, ATTN_NORM, 0, PITCH_NORM );
					}
				}
			}
		}
	}
	
	return PLUGIN_HANDLED;
}