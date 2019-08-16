CREATE TABLE `DKEFS` (
`CommentID` varchar(255) NOT NULL default '',
`UserID` varchar(255) default NULL,
`Examiner` varchar(255) default NULL,
`Testdate` timestamp DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
`Data_entry_completion_status` enum('Incomplete','Complete') NOT NULL default 'Incomplete',
`Date_taken` date DEFAULT NULL,
`Candidate_Age` varchar(255) DEFAULT NULL,
`Window_Difference` varchar(255) DEFAULT NULL,

Test_Version varchar(255) default NULL,
test_language varchar(255) default NULL,

Stroop_Condition1_scaled_score varchar(255) default NULL,
Stroop_Condition1_scaled_score_status enum('not_answered'),
Stroop_Condition2_scaled_score varchar(255) default NULL,
Stroop_Condition2_scaled_score_status enum('not_answered'),
Stroop_Condition3_scaled_score varchar(255) default NULL,
Stroop_Condition3_scaled_score_status enum('not_answered'),
Stroop_Condition4_scaled_score varchar(255) default NULL,
Stroop_Condition4_scaled_score_status enum('not_answered'),

Stroop_Condition1_2_composite_scaled_score varchar(255) default NULL,
Stroop_Condition1_2_composite_scaled_score_status enum('not_answered'),
Stroop_Condition3vs1_contrast_scaled_score varchar(255) default NULL,
Stroop_Condition3vs1_contrast_scaled_score_status enum('not_answered'),
Stroop_Condition4vs1_2_contrast_scaled_score varchar(255) default NULL,
Stroop_Condition4vs1_2_contrast_scaled_score_status enum('not_answered'),
Stroop_Condition4vs3_contrast_scaled_score varchar(255) default NULL,
Stroop_Condition4vs3_contrast_scaled_score_status enum('not_answered'),

z_score_Stroop_Condition1_scaled_score varchar(255) default NULL,
z_score_Stroop_Condition2_scaled_score varchar(255) default NULL,
z_score_Stroop_Condition3_scaled_score varchar(255) default NULL,
z_score_Stroop_Condition4_scaled_score varchar(255) default NULL,

PRIMARY KEY  (`CommentID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
