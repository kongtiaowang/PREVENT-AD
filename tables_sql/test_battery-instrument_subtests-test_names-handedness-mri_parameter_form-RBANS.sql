alter table test_battery add column `Timepoint` enum('01','02','03','other') DEFAULT NULL after Visit_label;

insert into test_names values ('', 'handedness', 'Edinburgh Handedness Inventory', 1, null);
insert into test_names values ('', 'mri_parameter_form', 'MRI Parameter Form', 1, null);
insert into test_names values ('', 'RBANS', 'Repeatable Battery for the Assessment of Neuropsychological Status (RBANS)', 1, null);

insert into test_battery values ('', 'handedness',0,0,"Y","Visit", null, "EN", null, 2, "N", null);
insert into test_battery values ('', 'mri_parameter_form',0,1,"Y","Visit", null, "EN", null, 2, "N", null);
insert into test_battery values ('', 'mri_parameter_form',0,1,"Y","Visit", null, "BL", null, 2, "N", null);
insert into test_battery values ('', 'mri_parameter_form',0,1,"Y","Visit", null, "FU", null, 2, "N", null);
insert into test_battery values ('', 'mri_parameter_form',0,1,"Y","Visit", null, "phantom", null, 2, "N", null);
insert into test_battery values ('', 'RBANS',0,1,"Y","Visit", null, "BL", null, 2, "N", null);
insert into test_battery values ('', 'RBANS',0,1,"Y","Visit", null, "FU", null, 2, "N", null);

-- disabling subtests page 1 cuz Top page is the first & only page 
-- insert into instrument_subtests values ('', 'handedness', 'handedness_page1', 'Edinburgh Handedness Inventory', 1);
insert into instrument_subtests values ('', 'mri_parameter_form', 'mri_parameter_form_page1', 'MRI Parameter Form', 1);
insert into instrument_subtests values ('', 'mri_parameter_form', 'mri_parameter_form_page2', 'MRI Parameter Form ASL', 2);
insert into instrument_subtests values ('', 'mri_parameter_form', 'mri_parameter_form_page3', 'MRI Parameter Form T1', 3);
insert into instrument_subtests values ('', 'mri_parameter_form', 'mri_parameter_form_page4', 'MRI Parameter Form BOLD', 4);
insert into instrument_subtests values ('', 'mri_parameter_form', 'mri_parameter_form_page5', 'MRI Parameter Form FLAIR', 5);
insert into instrument_subtests values ('', 'mri_parameter_form', 'mri_parameter_form_page6', 'MRI Parameter Form T2', 6);
insert into instrument_subtests values ('', 'mri_parameter_form', 'mri_parameter_form_page7', 'MRI Parameter Form DTI', 7);
insert into instrument_subtests values ('', 'mri_parameter_form', 'mri_parameter_form_page8', 'MRI Parameter Form Calibrated', 8);
insert into instrument_subtests values ('', 'mri_parameter_form', 'mri_parameter_form_page9', 'MRI Parameter Form MP2RAGE', 9);
insert into instrument_subtests values ('', 'RBANS', 'RBANS_page1', 'RBANS test info', 1);
insert into instrument_subtests values ('', 'RBANS', 'RBANS_page2', 'RBANS Raw and Index Scores', 2);
insert into instrument_subtests values ('', 'RBANS', 'RBANS_page3', 'RBANS Raw and Index Scores 2', 3);
insert into instrument_subtests values ('', 'RBANS', 'RBANS_page4', 'RBANS Raw and Index Scores 3', 4);
insert into instrument_subtests values ('', 'RBANS', 'RBANS_page5', 'RBANS Raw and Index Scores 4', 5);
