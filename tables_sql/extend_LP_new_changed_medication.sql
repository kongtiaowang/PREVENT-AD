alter table LP add column p_date_status enum('not_answered') after j_date_status;
alter table LP add column p_date date after j_date_status;
alter table LP add column p_new_change_med_status enum('not_answered') after j_date_status; 
alter table LP add column p_new_change_med text after j_date_status; 

alter table LP add column o_date_status enum('not_answered') after j_date_status;
alter table LP add column o_date date after j_date_status;
alter table LP add column o_new_change_med_status enum('not_answered') after j_date_status; 
alter table LP add column o_new_change_med text after j_date_status; 

alter table LP add column n_date_status enum('not_answered') after j_date_status;
alter table LP add column n_date date after j_date_status;
alter table LP add column n_new_change_med_status enum('not_answered') after j_date_status; 
alter table LP add column n_new_change_med text after j_date_status; 

alter table LP add column m_date_status enum('not_answered') after j_date_status;
alter table LP add column m_date date after j_date_status;
alter table LP add column m_new_change_med_status enum('not_answered') after j_date_status; 
alter table LP add column m_new_change_med text after j_date_status; 

alter table LP add column l_date_status enum('not_answered') after j_date_status;
alter table LP add column l_date date after j_date_status;
alter table LP add column l_new_change_med_status enum('not_answered') after j_date_status; 
alter table LP add column l_new_change_med text after j_date_status; 

alter table LP add column k_date_status enum('not_answered') after j_date_status;
alter table LP add column k_date date after j_date_status;
alter table LP add column k_new_change_med_status enum('not_answered') after j_date_status; 
alter table LP add column k_new_change_med text after j_date_status; 
