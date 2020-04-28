ALTER TABLE bids_export_files ADD COLUMN `ModalityType` VARCHAR(12) DEFAULT NULL;

UPDATE bids_export_files SET ModalityType='anat' WHERE FilePath LIKE '%/anat/%';
UPDATE bids_export_files SET ModalityType='fmap' WHERE FilePath LIKE '%/fmap/%';
UPDATE bids_export_files SET ModalityType='func' WHERE FilePath LIKE '%/func/%';
UPDATE bids_export_files SET ModalityType='asl'  WHERE FilePath LIKE '%/asl/%' ;
UPDATE bids_export_files SET ModalityType='dwi'  WHERE FilePath LIKE '%/dwi/%' ;