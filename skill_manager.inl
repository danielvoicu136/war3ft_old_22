SM_Init()
{
	// Set up the Skill Owners
	g_SkillOwner[SKILL_VAMPIRICAURA			]	= RACE_UNDEAD;
	g_SkillOwner[SKILL_UNHOLYAURA			]	= RACE_UNDEAD;
	g_SkillOwner[SKILL_LEVITATION			]	= RACE_UNDEAD;
	g_SkillOwner[ULTIMATE_SUICIDE			]	= RACE_UNDEAD;

	g_SkillOwner[SKILL_INVISIBILITY			]	= RACE_HUMAN;
	g_SkillOwner[SKILL_DEVOTION				]	= RACE_HUMAN;
	g_SkillOwner[SKILL_BASH					]	= RACE_HUMAN;
	g_SkillOwner[ULTIMATE_BLINK				]	= RACE_HUMAN;

	g_SkillOwner[SKILL_CRITICALSTRIKE		]	= RACE_ORC;
	g_SkillOwner[SKILL_CRITICALGRENADE		]	= RACE_ORC;
	g_SkillOwner[SKILL_REINCARNATION		]	= RACE_ORC;
	g_SkillOwner[ULTIMATE_CHAINLIGHTNING	]	= RACE_ORC;

	g_SkillOwner[SKILL_EVASION				]	= RACE_ELF;
	g_SkillOwner[SKILL_THORNS				]	= RACE_ELF;
	g_SkillOwner[SKILL_TRUESHOT				]	= RACE_ELF;
	g_SkillOwner[ULTIMATE_ENTANGLE			]	= RACE_ELF;

	g_SkillOwner[SKILL_PHOENIX				]	= RACE_BLOOD;
	g_SkillOwner[SKILL_BANISH				]	= RACE_BLOOD;
	g_SkillOwner[SKILL_SIPHONMANA			]	= RACE_BLOOD;
	g_SkillOwner[ULTIMATE_IMMOLATE			]	= RACE_BLOOD;
	g_SkillOwner[PASS_RESISTANTSKIN			]	= RACE_BLOOD;

	g_SkillOwner[SKILL_HEALINGWAVE			]	= RACE_SHADOW;
	g_SkillOwner[SKILL_HEX					]	= RACE_SHADOW;
	g_SkillOwner[SKILL_SERPENTWARD			]	= RACE_SHADOW;
	g_SkillOwner[ULTIMATE_BIGBADVOODOO		]	= RACE_SHADOW;
	g_SkillOwner[PASS_UNSTABLECONCOCTION	]	= RACE_SHADOW;

	g_SkillOwner[SKILL_FANOFKNIVES			]	= RACE_WARDEN;
	g_SkillOwner[SKILL_BLINK				]	= RACE_WARDEN;
	g_SkillOwner[SKILL_SHADOWSTRIKE			]	= RACE_WARDEN;
	g_SkillOwner[ULTIMATE_VENGEANCE			]	= RACE_WARDEN;
	g_SkillOwner[PASS_HARDENEDSKIN			]	= RACE_WARDEN;

	g_SkillOwner[SKILL_IMPALE				]	= RACE_CRYPT;
	g_SkillOwner[SKILL_SPIKEDCARAPACE		]	= RACE_CRYPT;
	g_SkillOwner[SKILL_CARRIONBEETLES		]	= RACE_CRYPT;
	g_SkillOwner[ULTIMATE_LOCUSTSWARM		]	= RACE_CRYPT;
	g_SkillOwner[PASS_ORB					]	= RACE_CRYPT;
	
	g_SkillOwner[SKILL_SHADOW				]	= RACE_DRAENEI;
	g_SkillOwner[SKILL_HEROIC				]	= RACE_DRAENEI;
	g_SkillOwner[SKILL_ABUNDENCE			]	= RACE_DRAENEI;
	g_SkillOwner[ULTIMATE_GIFT				]	= RACE_DRAENEI;

	
	g_SkillOwner[SKILL_RUN					]	= RACE_WORGEN;
	g_SkillOwner[SKILL_ABERRATION			]	= RACE_WORGEN;
	g_SkillOwner[SKILL_FORM					]	= RACE_WORGEN;
	g_SkillOwner[ULTIMATE_CLAWS				]	= RACE_WORGEN;

	g_SkillOwner[SKILL_TORENT				]	= RACE_BLOODELF;
	g_SkillOwner[SKILL_AFFINITY				]	= RACE_BLOODELF;
	g_SkillOwner[SKILL_BLOODEYES			]	= RACE_BLOODELF;
	g_SkillOwner[ULTIMATE_SLEEP				]	= RACE_BLOODELF;

	
	g_SkillOwner[SKILL_BERSERKING			]	= RACE_TROLL;
	g_SkillOwner[SKILL_REGENERATION			]	= RACE_TROLL;
	g_SkillOwner[SKILL_SHUFFLE				]	= RACE_TROLL;
	g_SkillOwner[ULTIMATE_STEALTH			]	= RACE_TROLL;
	
	g_SkillOwner[SKILL_SOUL					]	= RACE_WARLOCK;
	g_SkillOwner[SKILL_MAGIC				]	= RACE_WARLOCK;
	g_SkillOwner[SKILL_DRAIN				]	= RACE_WARLOCK;
	g_SkillOwner[ULTIMATE_ILUSION			]	= RACE_WARLOCK;
	g_SkillOwner[PASS_SEAL					]	= RACE_WARLOCK;
	
	g_SkillOwner[SKILL_ENERGY				]	= RACE_PRIEST;
	g_SkillOwner[SKILL_WORDS				]	= RACE_PRIEST;
	g_SkillOwner[SKILL_LIGHT				]	= RACE_PRIEST;
	g_SkillOwner[ULTIMATE_MIND				]	= RACE_PRIEST;
	g_SkillOwner[PASS_HEAVEN				]	= RACE_PRIEST;
	
	g_SkillOwner[SKILL_RAISE				]	= RACE_DEATH;
	g_SkillOwner[SKILL_PACT					]	= RACE_DEATH;
	g_SkillOwner[SKILL_POSESION				]	= RACE_DEATH;
	g_SkillOwner[ULTIMATE_SHADOW			]	= RACE_DEATH;
	g_SkillOwner[PASS_CONVERSION			]	= RACE_DEATH;
	
	g_SkillOwner[SKILL_WATER				]	= RACE_DRUID;
	g_SkillOwner[SKILL_TYPHOON				]	= RACE_DRUID;
	g_SkillOwner[SKILL_FIRE					]	= RACE_DRUID;
	g_SkillOwner[ULTIMATE_NATURA			]	= RACE_DRUID;
	g_SkillOwner[PASS_BALANCE				]	= RACE_DRUID;

	g_SkillOwner[SKILL_FROST_MAGE_ICE_SPLINTERS ] = RACE_FROST_MAGE;
	g_SkillOwner[SKILL_FROST_MAGE_ICE_ARROW		] = RACE_FROST_MAGE;
	g_SkillOwner[SKILL_FROST_MAGE_CONE_OF_COLD	] = RACE_FROST_MAGE;
	g_SkillOwner[ULTIMATE_FROST_MAGE_BLIZZARD	] = RACE_FROST_MAGE;

	g_SkillOwner[SKILL_LUCENT				] = RACE_LUNA;
	g_SkillOwner[SKILL_MOON					] = RACE_LUNA;
	g_SkillOwner[SKILL_BLESS				] = RACE_LUNA;
	g_SkillOwner[ULTIMATE_RACE_LUNA_ECLIPSE	] = RACE_LUNA;

	g_SkillOwner[SKILL_UNHOLY_RESURRECTION	] = RACE_NECROUMANT;
	g_SkillOwner[SKILL_BLACK_MANA			] = RACE_NECROUMANT;
	g_SkillOwner[SKILL_COLDSTRIKE			] = RACE_NECROUMANT;
	g_SkillOwner[ULTIMATE_BRAIN_SAP			] = RACE_NECROUMANT;

	g_SkillOwner[SKILL_DOUBLEDMG			] = RACE_MIRANA;
	g_SkillOwner[SKILL_HASTE				] = RACE_MIRANA;
	g_SkillOwner[SKILL_BOUNTY				] = RACE_MIRANA;
	g_SkillOwner[ULTIMATE_WALL				] = RACE_MIRANA;

	g_SkillOwner[SKILL_GRENADES				] = RACE_DWARF;
	g_SkillOwner[SKILL_MITHRIL				] = RACE_DWARF;
	g_SkillOwner[SKILL_AMMO					] = RACE_DWARF;
	g_SkillOwner[ULTIMATE_CONCUSSION		] = RACE_DWARF;
	g_SkillOwner[PASS_HUNTER				] = RACE_DWARF;

	g_SkillOwner[SKILL_PLASMA				] = RACE_RAZOR;
	g_SkillOwner[SKILL_UNSTABLE_CURRENT		] = RACE_RAZOR;
	g_SkillOwner[SKILL_STATIC				] = RACE_RAZOR;
	g_SkillOwner[ULTIMATE_EYE_OF_STORM		] = RACE_RAZOR;

	g_SkillOwner[ULTIMATE_TANK_SHIELD		] = RACE_TANK;

	// Set up the skill types
	g_SkillType[SKILL_VAMPIRICAURA			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_UNHOLYAURA			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_LEVITATION			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_SUICIDE			]	= SKILL_TYPE_ULTIMATE;

	g_SkillType[SKILL_INVISIBILITY			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_DEVOTION				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_BASH					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_BLINK				]	= SKILL_TYPE_ULTIMATE;

	g_SkillType[SKILL_CRITICALSTRIKE		]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_CRITICALGRENADE		]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_REINCARNATION			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_CHAINLIGHTNING		]	= SKILL_TYPE_ULTIMATE;

	g_SkillType[SKILL_EVASION				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_THORNS				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_TRUESHOT				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_ENTANGLE			]	= SKILL_TYPE_ULTIMATE;

	g_SkillType[SKILL_PHOENIX				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_BANISH				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_SIPHONMANA			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_IMMOLATE			]	= SKILL_TYPE_ULTIMATE;
	g_SkillType[PASS_RESISTANTSKIN			]	= SKILL_TYPE_PASSIVE;

	g_SkillType[SKILL_HEALINGWAVE			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_HEX					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_SERPENTWARD			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_BIGBADVOODOO		]	= SKILL_TYPE_ULTIMATE;
	g_SkillType[PASS_UNSTABLECONCOCTION		]	= SKILL_TYPE_PASSIVE;

	g_SkillType[SKILL_FANOFKNIVES			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_BLINK					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_SHADOWSTRIKE			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_VENGEANCE			]	= SKILL_TYPE_ULTIMATE;
	g_SkillType[PASS_HARDENEDSKIN			]	= SKILL_TYPE_PASSIVE;

	g_SkillType[SKILL_IMPALE				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_SPIKEDCARAPACE		]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_CARRIONBEETLES		]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_LOCUSTSWARM		]	= SKILL_TYPE_ULTIMATE;
	g_SkillType[PASS_ORB					]	= SKILL_TYPE_PASSIVE;
	
	g_SkillType[SKILL_SHADOW				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_HEROIC				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_ABUNDENCE				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_GIFT				]	= SKILL_TYPE_ULTIMATE;

	g_SkillType[SKILL_RUN					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_ABERRATION			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_FORM					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_CLAWS				]	= SKILL_TYPE_ULTIMATE;

	g_SkillType[SKILL_TORENT				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_AFFINITY				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_BLOODEYES				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_SLEEP				]	= SKILL_TYPE_ULTIMATE;

	
	g_SkillType[SKILL_BERSERKING			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_REGENERATION			]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_SHUFFLE				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_STEALTH			]	= SKILL_TYPE_ULTIMATE;
	
	g_SkillType[SKILL_SOUL					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_MAGIC					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_DRAIN					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_ILUSION			]	= SKILL_TYPE_ULTIMATE;
	g_SkillType[PASS_SEAL					]	= SKILL_TYPE_PASSIVE;

	
	g_SkillType[SKILL_ENERGY				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_WORDS					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_LIGHT					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_MIND				]	= SKILL_TYPE_ULTIMATE;
	g_SkillType[PASS_HEAVEN					]	= SKILL_TYPE_PASSIVE;
	
	g_SkillType[SKILL_RAISE					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_PACT					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_POSESION				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_SHADOW				]	= SKILL_TYPE_ULTIMATE;
	g_SkillType[PASS_CONVERSION				]	= SKILL_TYPE_PASSIVE;
	
	
	g_SkillType[SKILL_WATER					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_TYPHOON				]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_FIRE					]	= SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_NATURA				]	= SKILL_TYPE_ULTIMATE;
	g_SkillType[PASS_BALANCE				]	= SKILL_TYPE_PASSIVE;

	g_SkillType[SKILL_FROST_MAGE_ICE_SPLINTERS	] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_FROST_MAGE_ICE_ARROW		] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_FROST_MAGE_CONE_OF_COLD	] = SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_FROST_MAGE_BLIZZARD	] = SKILL_TYPE_ULTIMATE;

	g_SkillType[SKILL_LUCENT				] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_MOON					] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_BLESS					] = SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_RACE_LUNA_ECLIPSE	] = SKILL_TYPE_ULTIMATE;

	g_SkillType[SKILL_UNHOLY_RESURRECTION	] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_BLACK_MANA			] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_COLDSTRIKE			] = SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_BRAIN_SAP			] = SKILL_TYPE_ULTIMATE;

	g_SkillType[SKILL_DOUBLEDMG				] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_HASTE					] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_BOUNTY				] = SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_WALL				] = SKILL_TYPE_ULTIMATE;

	g_SkillType[SKILL_GRENADES				] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_MITHRIL				] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_AMMO					] = SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_CONCUSSION			] = SKILL_TYPE_ULTIMATE;
	g_SkillType[PASS_HUNTER					] = SKILL_TYPE_PASSIVE;

	g_SkillType[SKILL_PLASMA				] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_UNSTABLE_CURRENT		] = SKILL_TYPE_TRAINABLE;
	g_SkillType[SKILL_STATIC				] = SKILL_TYPE_TRAINABLE;
	g_SkillType[ULTIMATE_EYE_OF_STORM		] = SKILL_TYPE_ULTIMATE;

	g_SkillType[ULTIMATE_TANK_SHIELD		] = SKILL_TYPE_ULTIMATE;

	// Set up the skill order
	g_SkillOrder[SKILL_VAMPIRICAURA			]	= SKILL_POS_1;
	g_SkillOrder[SKILL_UNHOLYAURA			]	= SKILL_POS_2;
	g_SkillOrder[SKILL_LEVITATION			]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_SUICIDE			]	= SKILL_POS_4;

	g_SkillOrder[SKILL_INVISIBILITY			]	= SKILL_POS_1;
	g_SkillOrder[SKILL_DEVOTION				]	= SKILL_POS_2;
	g_SkillOrder[SKILL_BASH					]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_BLINK				]	= SKILL_POS_4;

	g_SkillOrder[SKILL_CRITICALSTRIKE		]	= SKILL_POS_1;
	g_SkillOrder[SKILL_CRITICALGRENADE		]	= SKILL_POS_2;
	g_SkillOrder[SKILL_REINCARNATION		]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_CHAINLIGHTNING	]	= SKILL_POS_4;

	g_SkillOrder[SKILL_EVASION				]	= SKILL_POS_1;
	g_SkillOrder[SKILL_THORNS				]	= SKILL_POS_2;
	g_SkillOrder[SKILL_TRUESHOT				]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_ENTANGLE			]	= SKILL_POS_4;

	g_SkillOrder[SKILL_PHOENIX				]	= SKILL_POS_1;
	g_SkillOrder[SKILL_BANISH				]	= SKILL_POS_2;
	g_SkillOrder[SKILL_SIPHONMANA			]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_IMMOLATE			]	= SKILL_POS_4;
	g_SkillOrder[PASS_RESISTANTSKIN			]	= SKILL_POS_NONE;

	g_SkillOrder[SKILL_HEALINGWAVE			]	= SKILL_POS_1;
	g_SkillOrder[SKILL_HEX					]	= SKILL_POS_2;
	g_SkillOrder[SKILL_SERPENTWARD			]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_BIGBADVOODOO		]	= SKILL_POS_4;
	g_SkillOrder[PASS_UNSTABLECONCOCTION	]	= SKILL_POS_NONE;

	g_SkillOrder[SKILL_FANOFKNIVES			]	= SKILL_POS_1;
	g_SkillOrder[SKILL_BLINK				]	= SKILL_POS_2;
	g_SkillOrder[SKILL_SHADOWSTRIKE			]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_VENGEANCE			]	= SKILL_POS_4;
	g_SkillOrder[PASS_HARDENEDSKIN			]	= SKILL_POS_NONE;

	g_SkillOrder[SKILL_IMPALE				]	= SKILL_POS_1;
	g_SkillOrder[SKILL_SPIKEDCARAPACE		]	= SKILL_POS_2;
	g_SkillOrder[SKILL_CARRIONBEETLES		]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_LOCUSTSWARM		]	= SKILL_POS_4;
	g_SkillOrder[PASS_ORB					]	= SKILL_POS_NONE;
	
	g_SkillOrder[SKILL_SHADOW				]	= SKILL_POS_1;
	g_SkillOrder[SKILL_HEROIC				]	= SKILL_POS_2;
	g_SkillOrder[SKILL_ABUNDENCE			]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_GIFT				]	= SKILL_POS_4;

	g_SkillOrder[SKILL_RUN					]	= SKILL_POS_1;
	g_SkillOrder[SKILL_ABERRATION			]	= SKILL_POS_2;
	g_SkillOrder[SKILL_FORM					]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_CLAWS				]	= SKILL_POS_4;

	g_SkillOrder[SKILL_TORENT				]	= SKILL_POS_1;
	g_SkillOrder[SKILL_AFFINITY				]	= SKILL_POS_2;
	g_SkillOrder[SKILL_BLOODEYES			]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_SLEEP				]	= SKILL_POS_4;

	g_SkillOrder[SKILL_BERSERKING			]	= SKILL_POS_1;
	g_SkillOrder[SKILL_REGENERATION			]	= SKILL_POS_2;
	g_SkillOrder[SKILL_SHUFFLE				]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_STEALTH			]	= SKILL_POS_4;
	
	g_SkillOrder[SKILL_SOUL					]	= SKILL_POS_1;
	g_SkillOrder[SKILL_MAGIC				]	= SKILL_POS_2;
	g_SkillOrder[SKILL_DRAIN				]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_ILUSION			]	= SKILL_POS_4;
	g_SkillOrder[PASS_SEAL					]	= SKILL_POS_NONE;
	
	g_SkillOrder[SKILL_ENERGY				]	= SKILL_POS_1;
	g_SkillOrder[SKILL_WORDS				]	= SKILL_POS_2;
	g_SkillOrder[SKILL_LIGHT				]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_MIND				]	= SKILL_POS_4;
	g_SkillOrder[PASS_HEAVEN				]	= SKILL_POS_NONE;
	
	g_SkillOrder[SKILL_RAISE				]	= SKILL_POS_1;
	g_SkillOrder[SKILL_PACT					]	= SKILL_POS_2;
	g_SkillOrder[SKILL_POSESION				]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_SHADOW			]	= SKILL_POS_4;
	g_SkillOrder[PASS_CONVERSION			]	= SKILL_POS_NONE;
	
	g_SkillOrder[SKILL_WATER				]	= SKILL_POS_1;
	g_SkillOrder[SKILL_TYPHOON				]	= SKILL_POS_2;
	g_SkillOrder[SKILL_FIRE					]	= SKILL_POS_3;
	g_SkillOrder[ULTIMATE_NATURA			]	= SKILL_POS_4;
	g_SkillOrder[PASS_BALANCE				]	= SKILL_POS_NONE;
	
	g_SkillOrder[SKILL_FROST_MAGE_ICE_SPLINTERS	] = SKILL_POS_1;
	g_SkillOrder[SKILL_FROST_MAGE_ICE_ARROW		] = SKILL_POS_2;
	g_SkillOrder[SKILL_FROST_MAGE_CONE_OF_COLD	] = SKILL_POS_3;
	g_SkillOrder[ULTIMATE_FROST_MAGE_BLIZZARD	] = SKILL_POS_4;

	g_SkillOrder[SKILL_LUCENT				] = SKILL_POS_1;
	g_SkillOrder[SKILL_MOON					] = SKILL_POS_2;
	g_SkillOrder[SKILL_BLESS				] = SKILL_POS_3;
	g_SkillOrder[ULTIMATE_RACE_LUNA_ECLIPSE	] = SKILL_POS_4;
	
	g_SkillOrder[SKILL_UNHOLY_RESURRECTION	] = SKILL_POS_1;
	g_SkillOrder[SKILL_BLACK_MANA			] = SKILL_POS_2;
	g_SkillOrder[SKILL_COLDSTRIKE			] = SKILL_POS_3;
	g_SkillOrder[ULTIMATE_BRAIN_SAP			] = SKILL_POS_4;

	g_SkillOrder[SKILL_DOUBLEDMG			] = SKILL_POS_1;
	g_SkillOrder[SKILL_HASTE				] = SKILL_POS_2;
	g_SkillOrder[SKILL_BOUNTY				] = SKILL_POS_3;
	g_SkillOrder[ULTIMATE_WALL				] = SKILL_POS_4;

	g_SkillOrder[SKILL_GRENADES				] = SKILL_POS_1;
	g_SkillOrder[SKILL_MITHRIL 				] = SKILL_POS_2;
	g_SkillOrder[SKILL_AMMO					] = SKILL_POS_3;
	g_SkillOrder[ULTIMATE_CONCUSSION		] = SKILL_POS_4;
	g_SkillOrder[PASS_HUNTER				] = SKILL_POS_NONE;

	g_SkillOrder[SKILL_PLASMA				] = SKILL_POS_1;
	g_SkillOrder[SKILL_UNSTABLE_CURRENT		] = SKILL_POS_2;
	g_SkillOrder[SKILL_STATIC				] = SKILL_POS_3;
	g_SkillOrder[ULTIMATE_EYE_OF_STORM		] = SKILL_POS_4;

	g_SkillOrder[ULTIMATE_TANK_SHIELD		] = SKILL_POS_4;
}

/***** NEW SKILL SET UP BELOW!! *****/

SM_SetPlayerRace( id, iRace )
{
	static i;

		// Loop through all possible skills to find all valid skills for this race
		for ( i = 0; i < MAX_SKILLS; i++ )
		{

			// Valid skill found, assign it to this player
			if ( g_SkillOwner[i] == iRace )
			{
				g_bPlayerSkills[id][i] = true;
			}
		}
	
}

// Function will reset all of the user's skill levels
SM_ResetSkillLevels( id )
{
	static i;

	for ( i = 0; i < MAX_SKILLS; i++ )
	{
		g_PlayerSkillLevel[id][i] = 0;
	}
}

// Function will reset what skills the user has
SM_ResetSkills( id )
{
	static i;

	for ( i = 0; i < MAX_SKILLS; i++ )
	{
		g_bPlayerSkills[id][i] = false;
	}
}

// Function will return the skill ID number based on the position (i.e. used after a skill is selected)
SM_GetSkillByPos( id, iPos )
{
	static i, j;
	j = 0;

	new iUserSkills[MAX_SKILLS] = {-1, ...};

	// Sort by trainable first
	for ( i = 0; i < MAX_SKILLS; i++ )
	{
		if ( g_bPlayerSkills[id][i] && g_SkillType[i] == SKILL_TYPE_TRAINABLE )
		{
			iUserSkills[j++] = i;
		}
	}

	// Then sort by ultimates
	for ( i = 0; i < MAX_SKILLS; i++ )
	{
		if ( g_bPlayerSkills[id][i] && g_SkillType[i] == SKILL_TYPE_ULTIMATE )
		{
			iUserSkills[j++] = i;
		}
	}

	// Then sort by passive
	for ( i = 0; i < MAX_SKILLS; i++ )
	{
		if ( g_bPlayerSkills[id][i] && g_SkillType[i] == SKILL_TYPE_PASSIVE )
		{
			iUserSkills[j++] = i;
		}
	}

	// Now lets return the position

	if ( iUserSkills[iPos] != -1 )
	{
		return iUserSkills[iPos];
	}

	return -1;
}

// Returns the user's level for a certain skill
SM_GetSkillLevel( id, skill_id, debug_id = -1 )
{
	if ( !SM_IsValidSkill( skill_id ) )
	{
		WC3_Log( false, "[0] Invalid skill: %d [%d]", skill_id, debug_id );

		log_error( AMX_ERR_NATIVE, "[0] Invalid skill: %d [%d]", skill_id, debug_id );

		return 0;
	}

	// User doesn't have this skill
	if ( !g_bPlayerSkills[id][skill_id] )
	{
		return -1;
	}

	// If it's a passive skill, we'll just return the player's current level
	if ( g_SkillType[skill_id] == SKILL_TYPE_PASSIVE )
	{
		return p_data[id][P_LEVEL];
	}

	return g_PlayerSkillLevel[id][skill_id];
}

// Set the user's skill level for a given skill
SM_SetSkillLevel( id, skill_id, iLevel, iDebugID )
{
	if ( !SM_IsValidSkill( skill_id ) )
	{
		WC3_Log( false, "[1] Invalid skill: %d (%d)", skill_id, iDebugID );

		log_error( AMX_ERR_NATIVE, "[1] Invalid skill: %d (%d)", skill_id, iDebugID );

		return;
	}

	// User doesn't have this skill
	if ( !g_bPlayerSkills[id][skill_id] )
	{
		return;
	}
	
	// We shouldn't be setting a passive skill's level!
	if ( g_SkillType[skill_id] == SKILL_TYPE_PASSIVE )
	{
		WC3_Log( false, "Setting a passive skill's level %d to %d (%d)", skill_id, iLevel, iDebugID );

		log_error( AMX_ERR_NATIVE, "Setting a passive skill's level %d to %d (%d)", skill_id, iLevel, iDebugID );

		return;
	}

	// Technically we shouldn't have a skill level EVER greater than 3 right?
	if ( iLevel > MAX_SKILL_LEVEL )
	{
		WC3_Log( false, "Setting skill %d to %d wtf?? (%d)", skill_id, iLevel, iDebugID );

		log_error( AMX_ERR_NATIVE, "Setting skill %d to %d wtf?? (%d)", skill_id, iLevel, iDebugID );

		return;
	}
	
	//static iLastSkillLevel;
	//iLastSkillLevel = g_PlayerSkillLevel[id][skill_id];

	// Set our new skill value
	g_PlayerSkillLevel[id][skill_id] = iLevel;

	// This will configure the skill (make any changes that should be necessary)
	//SM_SkillSet( id, skill_id, iLastSkillLevel, iLevel );
	SM_SkillSet( id, skill_id );

	return;
}


// Checks to see if a skill ID is valid
bool:SM_IsValidSkill( skill_id )
{
	if ( skill_id >= 0 && skill_id < MAX_SKILLS )
	{
		return true;
	}

	return false;
}

// Function will get a random skill for the user's current skills (great for bots)
SM_GetRandomSkill( id )
{

	// Make sure a skill is available
	if ( !SM_SkillAvailable( id ) )
	{
		return -1;
	}

	static iRandomSkill;
	

	// Initial condition selected
	iRandomSkill = random_num( 0, MAX_SKILLS - 1 );

	while ( !g_bPlayerSkills[id][iRandomSkill] )
	{
		iRandomSkill = random_num( 0, MAX_SKILLS - 1 );
	}

	return iRandomSkill;
}

SM_GetRandomSkillByType( id, type )
{

	// Make sure a skill is available
	if ( !SM_SkillAvailable( id ) )
	{
		return -1;
	}

	static iRandomSkill;
	

	// Initial condition selected
	iRandomSkill = random_num( 0, MAX_SKILLS - 1 );

	while ( !g_bPlayerSkills[id][iRandomSkill] || g_SkillType[iRandomSkill] != type )
	{
		iRandomSkill = random_num( 0, MAX_SKILLS - 1 );
	}

	return iRandomSkill;
}


bool:SM_SkillAvailable( id )
{
	static i;

	for ( i = 0; i < MAX_SKILLS; i++ )
	{
		if ( g_bPlayerSkills[id][i] )
		{
			return true;
		}
	}

	return false;
}

// Function will simply return the skill type
SM_GetSkillType( skill_id )
{
	if ( !SM_IsValidSkill( skill_id ) )
	{
		WC3_Log( false, "[2] Invalid skill: %d", skill_id );

		log_error( AMX_ERR_NATIVE, "[2] Invalid skill: %d", skill_id );

		return 0;
	}

	return g_SkillType[skill_id];
}

SM_TotalSkillPointsUsed( id )
{
	static i, iTotal;
	iTotal = 0;

	for ( i = 0; i < MAX_SKILLS; i++ )
	{
		if ( g_SkillType[i] == SKILL_TYPE_TRAINABLE || g_SkillType[i] == SKILL_TYPE_ULTIMATE )
		{
			if ( g_bPlayerSkills[id][i] )
			{
				iTotal += g_PlayerSkillLevel[id][i];
			}
		}
	}

	return iTotal;
}

// Function will return a skill of a certain type
SM_GetSkillOfType( id, type, iStart = 0 )
{
	static i;

	for ( i = iStart; i < MAX_SKILLS; i++ )
	{
		if ( g_bPlayerSkills[id][i] && g_SkillType[i] == type )
		{
			return i;
		}
	}

	return -1;
}

bool:SM_IsValidRace( iRace )
{
	if ( 1 <= iRace <= get_pcvar_num( CVAR_wc3_races ) )
	{
		return true;
	}

	return false;
}

// Prints debug info on a player to the console...
SM_DebugPrint( id )
{
	static iSkillID;
	new szSkillName[32];


	// **** Trainable ****
	WC3_Log( true, "=== Trainable ===" );
	
	iSkillID = SM_GetSkillOfType( id, SKILL_TYPE_TRAINABLE );
	while ( iSkillID != -1 )
	{
		LANG_GetSkillName( iSkillID, LANG_SERVER, szSkillName, 31, 5 );

		WC3_Log( true, "[%d] %s", iSkillID, szSkillName );

		iSkillID = SM_GetSkillOfType( id, SKILL_TYPE_TRAINABLE, iSkillID + 1 );
	}

	// **** Ultimates ****
	WC3_Log( true, "=== Ultimates ===" );
	
	iSkillID = SM_GetSkillOfType( id, SKILL_TYPE_ULTIMATE );
	while ( iSkillID != -1 )
	{
		LANG_GetSkillName( iSkillID, LANG_SERVER, szSkillName, 31, 6 );

		WC3_Log( true, "[%d] %s", iSkillID, szSkillName );

		iSkillID = SM_GetSkillOfType( id, SKILL_TYPE_ULTIMATE, iSkillID + 1 );
	}

	// **** Passive ****
	WC3_Log( true, "=== Passive ===" );
	
	iSkillID = SM_GetSkillOfType( id, SKILL_TYPE_PASSIVE );
	while ( iSkillID != -1 )
	{
		LANG_GetSkillName( iSkillID, LANG_SERVER, szSkillName, 31, 7 );

		WC3_Log( true, "[%d] %s", iSkillID, szSkillName );

		iSkillID = SM_GetSkillOfType( id, SKILL_TYPE_PASSIVE, iSkillID + 1 );
	}
}

// After we know which skill to give the user - we call this function to give it to them!
SM_SetSkill( id, iSkillID )
{
	if ( !SM_IsValidSkill( iSkillID ) )
	{
		WC3_Log( false, "[40] Invalid skill: %d", iSkillID );

		log_error( AMX_ERR_NATIVE, "[40] Invalid skill: %d", iSkillID );

		return;
	}

	// Get the user's current skill level
	new iCurrentLevel = SM_GetSkillLevel( id, iSkillID, 10 );

	if ( iCurrentLevel + 1 > MAX_SKILL_LEVEL )
	{
		WC3_Log( true, "Attempted to increase skill %d to %d", iSkillID, iCurrentLevel + 1 );

		return;
	}

	// Add one to their level!
	SM_SetSkillLevel( id, iSkillID, iCurrentLevel + 1, 6 );

	// User selected an ultimate + global cooldown is done
	if ( SM_GetSkillType( iSkillID ) == SKILL_TYPE_ULTIMATE )
	{
		ULT_IconHandler( id );
	}

	return;
}

// Given a player id - will simply give them a random skill point! - it will always give an ult @ level 6
// returns false if no point was given
SM_GiveRandomSkillPoint( id )
{
	// Then there is nothing to give!
	if ( SM_TotalSkillPointsUsed( id ) >= p_data[id][P_LEVEL] )
	{
		return false;
	}

	// Give them their ultimate if we can
	if ( p_data[id][P_LEVEL] >= MIN_ULT_LEVEL )
	{
		new iUltSkill = SM_GetRandomSkillByType( id, SKILL_TYPE_ULTIMATE );
		
		if ( iUltSkill != -1 && SM_GetSkillLevel( id, iUltSkill, 11 ) == 0 )
		{
			// Set up the skill...
			SM_SetSkill( id, iUltSkill );

			//client_print( id, print_chat, "[DEBUG] Ultimate given: %d", iUltSkill );

			return true;
		}
	}
	
	new iRandomSkill = SM_GetRandomSkillByType( id, SKILL_TYPE_TRAINABLE );
	new iSkillLevel = SM_GetSkillLevel( id, iRandomSkill, 12 );

	// Sweetest conditional statement ever
	while ( iSkillLevel + 1 > MAX_SKILL_LEVEL || p_data[id][P_LEVEL] <= 2 * iSkillLevel )
	{
		//server_print( "[%d:%d] %d >= %d || %d <= %d", iRandomSkill, iSkillLevel, iSkillLevel + 1, MAX_SKILL_LEVEL, p_data[id][P_LEVEL], 2 * iSkillLevel );

		iRandomSkill = SM_GetRandomSkillByType( id, SKILL_TYPE_TRAINABLE );
		iSkillLevel = SM_GetSkillLevel( id, iRandomSkill, 13 );
	}
			
	// Set up the skill...
	SM_SetSkill( id, iRandomSkill );

	//client_print( id, print_chat, "[DEBUG] (%d) Trainable given - from %d to %d", iRandomSkill, iSkillLevel, iSkillLevel + 1 );

	return true;
}

// After a user's skill has changed - the skill is configured here!
//SM_SkillSet( id, iSkillID, iPreviousSkillLevel = 0, iNewSkillLevel = 0 )
SM_SkillSet( id, iSkillID )
{
	switch( iSkillID )
	{
		case SKILL_UNHOLYAURA:				// Undead's Unholy Aura
		{
			SHARED_SetSpeed( id );
		}

		case SKILL_HASTE:					// Mirana's Haste Aura
		{
			SHARED_SetSpeed(id);
		}

		case SKILL_LEVITATION:				// Undead's Levitation
		{
			SHARED_SetGravity( id );
		}

		case SKILL_INVISIBILITY:			// Human's Invisibility
		{
			SHARED_INVIS_Set( id );
		}

		case SKILL_DEVOTION:				// Human's Devotion Aura
		{
			HU_DevotionAura( id );
		}

		case SKILL_PHOENIX:					// Blood Mage's Phoenix
		{
			BM_PhoenixCheck( id );
		}

		case SKILL_HEALINGWAVE:				// Shadow Hunter's Healing Wave
		{
			SH_HealingWave( id )
		}
		
		case SKILL_ABUNDENCE:				// Draenei Abundence
		{
			DR_Abundence( id )
		}

		
		case SKILL_REGENERATION:				// Troll Regeneration
		{
			 TR_Regeneration( id )
		}

		case SKILL_SERPENTWARD:				// Shadow Hunter's Serpent Ward
		{
			SH_SerpentWard( id );
		}

		case SKILL_LIGHT:				// Priest Light Ward
		{
			PR_LightWard( id );
		}

		case SKILL_BLINK:					// Warden's Blink
		{
			WA_Blink( id );
		}
		case SKILL_MAGIC:					// Warlock Magic essence 
		{
			WK_Magic( id );
		}
		case SKILL_DRAIN:					// Warlock Drain Life 
		{
			WK_DrainLife( id );
		}
		case SKILL_BLACK_MANA:              // Necro Drain Mana
		{
			NM_BlackMana( id );
		}
	}

	return;
}