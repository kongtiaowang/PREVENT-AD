alter table participant_status add column naproxen_ITT enum('yes','no');
alter table participant_status_history add column naproxen_ITT enum('yes','no');

alter table participant_status add column naproxen_mITT enum('yes','no');
alter table participant_status_history add column naproxen_mITT enum('yes','no');

alter table participant_status add column MCI_converter enum('yes','no');
alter table participant_status_history add column MCI_converter enum('yes','no');

alter table participant_status add column MCI_converter_confirmed_onset varchar(255);
alter table participant_status_history add column MCI_converter_confirmed_onset varchar(255);
