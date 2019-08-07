CREATE TABLE `TMT` (
`CommentID` varchar(255) NOT NULL default '',
`UserID` varchar(255) default NULL,
`Examiner` varchar(255) default NULL,
`Testdate` timestamp DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
`Data_entry_completion_status` enum('Incomplete','Complete') NOT NULL default 'Incomplete',
`Date_taken` date DEFAULT NULL,
`Candidate_Age` varchar(255) DEFAULT NULL,
`Window_Difference` varchar(255) DEFAULT NULL,

part_a_time varchar(255) default NULL,
part_a_time_status enum('not_answered'),
part_a_errors varchar(255) default NULL,
part_a_errors_status enum('not_answered'),

part_b_time varchar(255) default NULL,
part_b_time_status enum('not_answered'),
part_b_errors varchar(255) default NULL,
part_b_errors_status enum('not_answered'),

z_score varchar(255) default NULL,

PRIMARY KEY  (`CommentID`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;



