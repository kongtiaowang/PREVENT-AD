alter table participant_status add column naproxen_ITT enum('yes','no');
alter table participant_status_history add column naproxen_ITT enum('yes','no');

alter table participant_status add column naproxen_mITT enum('yes','no');
alter table participant_status_history add column naproxen_mITT enum('yes','no');
