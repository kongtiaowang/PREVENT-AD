CREATE TABLE `TMT` (
`CommentID` varchar(255) NOT NULL default '',
`UserID` varchar(255) default NULL,
`Examiner` varchar(255) default NULL,
`Testdate` timestamp DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
`Data_entry_completion_status` enum('Incomplete','Complete') NOT NULL default 'Incomplete',
`Date_taken` date DEFAULT NULL,
`Candidate_Age` varchar(255) DEFAULT NULL,
`Window_Difference` varchar(255) DEFAULT NULL,

`Test_Version` varchar(255) DEFAULT NULL,
`test_language` varchar(255) DEFAULT NULL,
`Test_Version` varchar(255) DEFAULT NULL,
`Test_Version` varchar(255) DEFAULT NULL,
`Test_Version` varchar(255) DEFAULT NULL,


TMT_A_time varchar(255) default NULL,
TMT_A_time_status enum('not_answered'),
TMT_A_errors varchar(255) default NULL,
TMT_A_errors_status enum('not_answered'),

TMT_B_time varchar(255) default NULL,
TMT_B_time_status enum('not_answered'),
TMT_B_errors varchar(255) default NULL,
TMT_B_errors_status enum('not_answered'),

TMT_Total_Time varchar(255) default NULL,
TMT_Total_Error varchar(255) default NULL,

z_score_part_a varchar(255) default NULL,
z_score_part_b varchar(255) default NULL,

PRIMARY KEY  (`CommentID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;



