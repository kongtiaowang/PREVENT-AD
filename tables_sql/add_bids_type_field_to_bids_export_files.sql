ALTER TABLE bids_export_files ADD COLUMN `ModalityType`    VARCHAR(12) DEFAULT NULL;
ALTER TABLE bids_export_files ADD COLUMN `BehaviouralType` VARCHAR(30) DEFAULT NULL;
ALTER TABLE bids_export_files ADD COLUMN `SessionID` INT(10) UNSIGNED DEFAULT NULL;

UPDATE bids_export_files SET ModalityType='anat' WHERE FilePath LIKE '%/anat/%';
UPDATE bids_export_files SET ModalityType='fmap' WHERE FilePath LIKE '%/fmap/%';
UPDATE bids_export_files SET ModalityType='func' WHERE FilePath LIKE '%/func/%';
UPDATE bids_export_files SET ModalityType='asl'  WHERE FilePath LIKE '%/asl/%' ;
UPDATE bids_export_files SET ModalityType='dwi'  WHERE FilePath LIKE '%/dwi/%' ;

UPDATE bids_export_files SET BehaviouralType='dataset_description'    WHERE FilePath LIKE '%/dataset_description.json' AND BIDSFileLevel='study';
UPDATE bids_export_files SET BehaviouralType='bids-validator-config'  WHERE FilePath LIKE '%/.bids-validator-config.json' AND BIDSFileLevel='study';
UPDATE bids_export_files SET BehaviouralType='README'                 WHERE FilePath LIKE '%/README' AND BIDSFileLevel='study';
UPDATE bids_export_files SET BehaviouralType='participants_list_file' WHERE FilePath LIKE '%/participants%' AND BIDSFileLevel='study';
UPDATE bids_export_files SET BehaviouralType='session_list_of_scans'  WHERE FilePath LIKE '%_scans%' AND BIDSFileLevel='session';
