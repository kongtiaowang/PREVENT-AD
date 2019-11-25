create table DKEFS_Color_Naming (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `scaled_score` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Word_Reading (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `scaled_score` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Inhibition (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `scaled_score` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Switching (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `scaled_score` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Color_Naming_Word_Reading (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `raw_score` int(3) DEFAULT NULL,
  `scaled_score` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Inhibition_vs_Color_Naming (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `raw_score` int(3) DEFAULT NULL,
  `scaled_score` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Switching_vs_Color_Naming_Word_Reading (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `raw_score` int(3) DEFAULT NULL,
  `scaled_score` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Switching_vs_Inhibition (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `raw_score` int(3) DEFAULT NULL,
  `scaled_score` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Switching_vs_Color_Naming (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `raw_score` int(3) DEFAULT NULL,
  `scaled_score` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Switching_vs_Word_Reading (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `raw_score` int(3) DEFAULT NULL,
  `scaled_score` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);


create table DKEFS_Color_Naming_Total_Errors_Percentile (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `percentile` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Word_Reading_Total_Errors_Percentile (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `percentile` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Inhibition_Total_Corrected_Errors_Percentile (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `percentile` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);
create table DKEFS_Inhibition_Total_Uncorrected_Errors_Percentile (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `percentile` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);
create table DKEFS_Inhibition_Total_Errors (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `percentile` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Switching_Total_Corrected_Errors_Percentile (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `percentile` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);

create table DKEFS_Switching_Total_Uncorrected_Errors_Percentile (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `percentile` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);
create table DKEFS_Switching_Total_Errors (
  `ID` int(3) unsigned NOT NULL AUTO_INCREMENT,
  `age` int(3) DEFAULT NULL,
  `raw_score` int(3) DEFAULT NULL,
  `percentile` int(3) DEFAULT NULL,
  PRIMARY KEY (`ID`)
);
