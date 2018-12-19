<?php

class NDB_BVL_Instrument_mri_parameter_form extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $yes_no = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
    var $yes_no_partial = array(""=>NULL, "No"=>"No", "Complete"=>"Yes, Complete Acquisition", "Partial"=>"Yes, Partial Acquisition", "not_answered"=>"Not Answered");
    var $oneToTen = array();
    var $uploadFiles = array('BOLD_Encoding_Enrollment_physiological_data1', 'BOLD_Encoding_Enrollment_physiological_data2', 'BOLD_Encoding_Enrollment_task1', 'BOLD_Encoding_Enrollment_task2', 'BOLD_Retrieval_Enrollment_physiological_data1', 'BOLD_Retrieval_Enrollment_physiological_data2', 'BOLD_Retrieval_Enrollment_task1', 'BOLD_Retrieval_Enrollment_task2', 'BOLD_Resting_physiological_data1', 'BOLD_Resting_physiological_data2', 'BOLD_Resting_physiological_data3', 'BOLD_Resting_physiological_data4', 'BOLD_Encoding_physiological_data1', 'BOLD_Encoding_physiological_data2', 'BOLD_Encoding_task1', 'BOLD_Encoding_task2', 'BOLD_Retrieval_physiological_data1', 'BOLD_Retrieval_physiological_data2', 'BOLD_Retrieval_task1', 'BOLD_Retrieval_task2', 'ASL_physiological_data1', 'Calibrated_fMRI_physiological_data1', 'Calibrated_fMRI_physiological_data2', 'msDWI_b0_AP_physiological_data1', 'msDWI_b0_PA_physiological_data1', 'msDWI_b1000_AP_physiological_data1', 'msDWI_b1000_PA_physiological_data1', 'msDWI_b2000_AP_physiological_data1', 'msDWI_b2000_PA_physiological_data1');
    var $visitLabel;
    var $lego_phantom;
    var $living_phantom;
    var $dqt;

    /**
     * sets up basic data, such as the HTML_Quickform object, and so on.
     *
     * @param string $commentID  the CommentID identifying the data to load
     * @param string $page       if a multipage form, the page to show
     * @return void
     * @access public
     */
    function setup($commentID = NULL, $page = NULL){

        $this->formType="XIN";
        $this->form = new LorisForm('test_form');
        $this->page = $page;            // page label (number or
        // string - used by
        // user-defined child classes)

        // set the object properties
        $this->testName = "mri_parameter_form";           // test_names.Test_name
        $this->table = 'mri_parameter_form';             // name of table containing

        // data keyed by commentID
        $this->commentID = $commentID;

        //The array of dates/timestamps to convert to database dates/timestamps
        //Any HTML_Quickform date elements must be listed here
        $this->dateTimeFields=array("Date_taken", "wait_time", "total_duration", "T1_Scan_done", "FLAIR_Scan_done", "Fieldmap_DTI_Scan_done", "DTI64_Scan_done", "Fieldmap_BOLD_Scan_done", "BOLD_Encoding_Enrollment_Scan_done", "BOLD_Retrieval_Enrollment_Scan_done", "BOLD_Resting_Scan_done", "BOLD_Encoding_Scan_done", "GRE_T2_star_Scan_done", "BOLD_Retrieval_Scan_done", "High_res_T1W_TI_Scan_done", "High_res_T1W_Scan_done", "ASL_Scan_done", "T1_Scan_done_50mm", "FLAIR_Scan_done_50mm", "GRE_T2_star_Scan_done_50mm", "GRE_T2_star_Scan_done_104mm", "GRE_T2_star_Scan_done_104mm_50mm", "DTI20_b0_Scan_done", "DTI20_b2000_Scan_done", "DTI20_b3000_Scan_done", "T1_2_Scan_done", "Calibrated_fMRI_Scan_done", "Fieldmap_Calibrated_fMRI_Scan_done", "MP2RAGE_Scan_done", "High_res_T2_Scan_done", "Multi_echo_T2_Scan_done", "msDWI_b0_AP_Scan_done", "msDWI_b0_PA_Scan_done", "msDWI_b1000_AP_Scan_done", "msDWI_b1000_PA_Scan_done", "msDWI_b2000_AP_Scan_done", "msDWI_b2000_PA_Scan_done");

        $this->_requiredElements = array('Date_taken', 'Examiner', 'T1_Scan_done', 'coil_selection');

        $config =& NDB_Config::singleton();
        $this->dateOptions = array(
                'language' => 'en',
                'format'   => 'YMd',
                'minYear'  => $config->getSetting('startYear'),
                'maxYear'  => $config->getSetting('endYear'),
                'addEmptyOption' => true,
                'emptyOptionValue' => null
                );

        $db =& Database::singleton();

        $query = "SELECT * FROM ".$this->table." WHERE CommentID='".$this->getCommentID()."'";
        $record = $db->pselectRow($query, array());

        $range = array_combine(range(0, 10), range(0, 10));
        $this->oneToTen = array(null=>"") + ($range) + array("not_answered" => "Not Answered");

        if (isset($_REQUEST['sessionID'])) {
            $this->visitLabel = $db->pselectOne("SELECT Visit_label from session where ID = '" . $_REQUEST['sessionID'] . "'", array());
        }
        // necessary for DQT purposes...to catch all fields on form
        if (empty($_REQUEST['sessionID'])) {
            $this->dqt = true;
        }
        if (isset($this->visitLabel)) {
            $this->lego_phantom = NULL;
            $this->living_phantom = NULL;
        }
        if (substr_compare($this->visitLabel, 'lego_phantom', 0, 12) == 0) {
            $this->lego_phantom = true;
            $this->living_phantom = false;
        }
        if (substr_compare($this->visitLabel, 'living_phantom', 0, 14) == 0) {
            $this->living_phantom = true;
            $this->lego_phantom = false;
        }

        $this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'general_comments', 'T1_Comments', 'FLAIR_Comments', 'Fieldmap_DTI_Comments', 'DTI64_Comments', 'Fieldmap_BOLD_Comments', 'BOLD_Encoding_Enrollment_Comments', 'BOLD_Retrieval_Enrollment_Comments', 'BOLD_Resting_Comments', 'BOLD_Encoding_Comments', 'GRE_T2_star_Comments', 'High_res_T1W_TI_Comments', 'High_res_T1W_Comments', 'BOLD_Retrieval_Comments', 'ASL_Comments', 'BOLD_Encoding_Enrollment_physiological_data1_file_name', 'BOLD_Encoding_Enrollment_physiological_data1_file_type', 'BOLD_Encoding_Enrollment_physiological_data1_data_dir', 'BOLD_Encoding_Enrollment_physiological_data2_file_name', 'BOLD_Encoding_Enrollment_physiological_data2_file_type', 'BOLD_Encoding_Enrollment_physiological_data2_data_dir', 'BOLD_Encoding_Enrollment_task1_file_name', 'BOLD_Encoding_Enrollment_task1_file_type', 'BOLD_Encoding_Enrollment_task1_data_dir', 'BOLD_Encoding_Enrollment_task2_file_name', 'BOLD_Encoding_Enrollment_task2_file_type', 'BOLD_Encoding_Enrollment_task2_data_dir', 'BOLD_Retrieval_Enrollment_physiological_data1_file_name', 'BOLD_Retrieval_Enrollment_physiological_data1_file_type', 'BOLD_Retrieval_Enrollment_physiological_data1_data_dir', 'BOLD_Retrieval_Enrollment_physiological_data2_file_name','BOLD_Retrieval_Enrollment_physiological_data2_file_type', 'BOLD_Retrieval_Enrollment_physiological_data2_data_dir', 'BOLD_Retrieval_Enrollment_task1_file_name', 'BOLD_Retrieval_Enrollment_task1_file_type', 'BOLD_Retrieval_Enrollment_task1_data_dir', 'BOLD_Retrieval_Enrollment_task2_file_name', 'BOLD_Retrieval_Enrollment_task2_file_type', 'BOLD_Retrieval_Enrollment_task2_data_dir', 'BOLD_Resting_physiological_data1_file_name', 'BOLD_Resting_physiological_data1_file_type', 'BOLD_Resting_physiological_data1_data_dir', 'BOLD_Resting_physiological_data2_file_name', 'BOLD_Resting_physiological_data2_file_type', 'BOLD_Resting_physiological_data2_data_dir', 'BOLD_Resting_physiological_data3_file_name', 'BOLD_Resting_physiological_data3_file_type', 'BOLD_Resting_physiological_data3_data_dir', 'BOLD_Resting_physiological_data4_file_name', 'BOLD_Resting_physiological_data4_file_type', 'BOLD_Resting_physiological_data4_data_dir', 'BOLD_Encoding_physiological_data1_file_name', 'BOLD_Encoding_physiological_data1_file_type', 'BOLD_Encoding_physiological_data1_data_dir', 'BOLD_Encoding_physiological_data2_file_name', 'BOLD_Encoding_physiological_data2_file_type', 'BOLD_Encoding_physiological_data2_data_dir', 'BOLD_Encoding_task1_file_name', 'BOLD_Encoding_task1_file_type', 'BOLD_Encoding_task1_data_dir', 'BOLD_Encoding_task2_file_name', 'BOLD_Encoding_task2_file_type', 'BOLD_Encoding_task2_data_dir', 'BOLD_Retrieval_physiological_data1_file_name', 'BOLD_Retrieval_physiological_data1_file_type', 'BOLD_Retrieval_physiological_data1_data_dir', 'BOLD_Retrieval_physiological_data2_file_name', 'BOLD_Retrieval_physiological_data2_file_type', 'BOLD_Retrieval_physiological_data2_data_dir', 
        'BOLD_Retrieval_task1_file_name', 'BOLD_Retrieval_task1_file_name',  'BOLD_Retrieval_task1_file_type',  'BOLD_Retrieval_task1_data_dir', 'BOLD_Retrieval_task2_file_name', 'BOLD_Retrieval_task2_file_type', 'BOLD_Retrieval_task2_data_dir', 'ASL_physiological_data1_file_name','ASL_physiological_data1_file_type', 'ASL_physiological_data1_data_dir', 'T1_Comments_50mm', 'FLAIR_Comments_50mm', 'GRE_T2_star_Comments_50mm', 'GRE_T2_star_Comments_104mm', 'GRE_T2_star_Comments_104mm_50mm', 'DTI20_b0_Comments', 'DTI20_b2000_Comments', 'DTI20_b3000_Comments', 'T1_2_Comments', 'Calibrated_fMRI_Comments', 'Calibrated_fMRI_physiological_data1_file_name', 'Calibrated_fMRI_physiological_data1_file_type', 'Calibrated_fMRI_physiological_data1_data_dir', 'Calibrated_fMRI_physiological_data2_file_name', 'Calibrated_fMRI_physiological_data2_file_type', 'Calibrated_fMRI_physiological_data2_data_dir', 'Fieldmap_Calibrated_fMRI_Comments', 'msDWI_b0_AP_physiological_data1_file_name', 'msDWI_b0_AP_physiological_data1_file_type', 'msDWI_b0_AP_physiological_data1_data_dir', 'msDWI_b0_PA_physiological_data1_file_name', 'msDWI_b0_PA_physiological_data1_file_type', 'msDWI_b0_PA_physiological_data1_data_dir', 'msDWI_b1000_AP_physiological_data1_file_name', 'msDWI_b1000_AP_physiological_data1_file_type', 'msDWI_b1000_AP_physiological_data1_data_dir', 'msDWI_b1000_PA_physiological_data1_file_name', 'msDWI_b1000_PA_physiological_data1_file_type', 'msDWI_b1000_PA_physiological_data1_data_dir', 'msDWI_b2000_AP_physiological_data1_file_name', 'msDWI_b2000_AP_physiological_data1_file_type','msDWI_b2000_AP_physiological_data1_data_dir', 'msDWI_b2000_PA_physiological_data1_file_name', 'msDWI_b2000_PA_physiological_data1_file_type', 'msDWI_b2000_PA_physiological_data1_data_dir'); 
        // setup the form
        $this->_setupForm();
    }

    /**
     * method to build the HTML_Quickform object into a paged form
     *
     * @return void
     * @access private
     */
    function _setupForm(){
        if(preg_match("/mri_parameter_form(_page[0-9]+)/",$this->page,$matches)){
            call_user_func(array($this, $matches[1]));
        } else {
            $this->_main();
        }

        $this->form->addFormRule(array(&$this,'XINValidate'));

    }

    function _main(){
        // display test name
        $this->form->addElement('header', 'instrument_title', "MRI Parameter Form");
        $this->form->addElement("static", null, "</br>");

        // automatically adds examiner & date of administration
        $this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("textarea", "general_comments", "Comments:", array('cols'=>25, 'rows'=>4));
        $this->XINRegisterRule("general_comments", array("{general_comments}{@}=={@}NEVER_REQUIRED"));
    }

    function _page1(){
        $this->form->addElement('header', 'instrument_title', "MRI Parameter Form");
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('select', 'session_attempts', 'Number of session attempts', array(""=>NULL, "0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3","4"=>"4","5"=>"5","not_answered"=>"Not Answered"));
        $this->addTextAreaElement('session_attempts_comments', 'Comments', array('session_attempts_comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('select', 'coil_selection', 'Coil selection:', array(""=>NULL, "12ch"=>"12ch", "32ch"=>"32ch","not_answered"=>"Not Answered"));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement("static", null, "<i>Enter data only for the scans acquired at this visit as indicated below (leave the remainder blank):</i>");
        if (preg_match('/EN/', $this->visitLabel)) {
            $this->form->addElement("static", null, "1. T1W ADNI</br>2. FLAIR</br>3. Fieldmap for DTI</br>4. DTI</br>5. Encoding (enrolment)</br>6. Retrieval (enrolment)</br></br>");
        } elseif ($this->lego_phantom) {
            $this->form->addElement("static", null, "1. T1W ADNI</br>2. FLAIR</br>3. GRE T2*</br>4. GRE T2*(-104mm)</br></br>");
        } elseif ($this->living_phantom) {
            $this->form->addElement("static", null, "1. ASL</br>2. T1W ADNI</br>3. Resting BOLD</br>4. FLAIR</br>5. Fieldmap for DTI</br>6. 64 dir DTI</br>7. 20 dir DTI b0</br>8. 20 dir DTI b2000</br>9. 20 dir DTI b3000</br></br>");
        } elseif (preg_match('/FU24/', $this->visitLabel)) {
            $this->form->addElement("static", null, "1. ASL</br>2. Fieldmap for BOLD</br>3. Resting BOLD</br>4. Encoding BOLD (not Enrolment)</br>5. T1W ADNI (Scan 1 + Scan 2)</br>6. GRE T2*</br>7. Retrieval BOLD (not Enrolment)</br>10. FLAIR</br>11. Fieldmap for DTI</br>12. 64 dir DTI</br></br>");
        } elseif (preg_match('/FU36/', $this->visitLabel) || preg_match('/FU60/', $this->visitLabel)) {
            $this->form->addElement("static", null, "1. T1W ADNI</br>2. Fieldmap for BOLD</br>3. Resting BOLD</br>4. FLAIR</br>5. GRE T2</br>6. Fieldmap for DTI</br>7. 64 dir DTI</br>8. T1W ADNI</br>9. Calibrated fMRI</br>10. Calibrated fMRI fieldmaps</br></br>");
        } elseif (preg_match('/FU12/', $this->visitLabel) || preg_match('/BL/', $this->visitLabel)) {
            $this->form->addElement("static", null, "1. ASL</br>2. Fieldmap for BOLD</br>3. Resting BOLD</br>4. Encoding BOLD (not Enrolment)</br>5. T1W ADNI</br>6. GRE T2*</br>7. Retrieval BOLD (not Enrolment)</br>8. High res. T1W (TI 900) (if done)</br>9. High res. T1W (no TI) (if done)</br></br>");
        } elseif (preg_match('/POIWA00/', $this->visitLabel)) {
            $this->form->addElement("static", null, "1. T1 (ADNI)<br>2. 3D-FLAIR<br>3. msDWI b0 AP<br>4. msDWI b0 PA<br>5. msDWI b1000 AP<br>6. msDWI b1000 PA<br>7. msDWI b2000 AP<br>8. msDWI b2000 PA");
        } else {
            $this->form->addElement("static", null, "Invalid visit");
        }

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "<i>Note that for any sequence, the number of scan attempts includes successful and unsuccessful attempts. Number of scan attempts should be >= number of complete scans.</i>");
        $this->form->addElement("static", null, "</br>");

        $this->addTextElement("technologist", "Technologist:");
        $this->addHourMinElement("wait_time", "Wait Time for Scanner (h:m)");
        $this->addHourMinElement("total_duration", "Total Duration of Session (h:m)");

        $this->form->addElement('header', null, 'Localizer + T2 Sag');
        $this->form->addElement('static', null, 'Scan time: 1-2 min (exact details are not critical)');

        $this->form->addElement("static", null, "</br>");

    }

    function rules() {

        $db =& Database::singleton();

        $coil_selection = $db->pselectOne("SELECT coil_selection FROM mri_parameter_form WHERE CommentID='".$this->getCommentID()."'",array());

$this->XINRegisterRule("technologist", array("technologist{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("technologist_status", array("technologist_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("wait_time", array("wait_time{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("wait_time_status", array("wait_time_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("total_duration", array("total_duration{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("total_duration_status", array("total_duration_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_Scan_done", array("T1_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_2_Scan_done", array("T1_2_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_Scan_done_date", array("T1_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_2_Scan_done_date", array("T1_2_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_Scan_done_date_status", array("T1_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_2_Scan_done_date_status", array("T1_2_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_number_attempts", array("T1_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_2_number_attempts", array("T1_2_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_Comments", array("T1_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_2_Comments", array("T1_2_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_Comments_status", array("T1_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_2_Comments_status", array("T1_2_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_Scan_done", array("FLAIR_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_Scan_done_date", array("FLAIR_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_Scan_done_date_status", array("FLAIR_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_number_attempts", array("FLAIR_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_Comments", array("FLAIR_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_Comments_status", array("FLAIR_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_DTI_Scan_done", array("Fieldmap_DTI_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_DTI_Scan_done_date", array("Fieldmap_DTI_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_DTI_Scan_done_date_status", array("Fieldmap_DTI_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_DTI_1_number_attempts", array("Fieldmap_DTI_1_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_DTI_2_number_attempts", array("Fieldmap_DTI_2_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_DTI_number_complete_scans", array("Fieldmap_DTI_number_complete_scans{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_DTI_1_order", array("Fieldmap_DTI_1_order{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_DTI_2_order", array("Fieldmap_DTI_2_order{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_DTI_Comments", array("Fieldmap_DTI_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_DTI_Comments_status", array("Fieldmap_DTI_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI64_Scan_done", array("DTI64_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI64_Scan_done_date", array("DTI64_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI64_Scan_done_date_status", array("DTI64_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI64_number_attempts", array("DTI64_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI64_Comments", array("DTI64_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI64_Comments_status", array("DTI64_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD_Scan_done", array("Fieldmap_BOLD_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD_Scan_done_date", array("Fieldmap_BOLD_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD_Scan_done_date_status", array("Fieldmap_BOLD_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD_1_number_attempts", array("Fieldmap_BOLD_1_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD_2_number_attempts", array("Fieldmap_BOLD_2_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD_3_number_attempts", array("Fieldmap_BOLD_3_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD_4_number_attempts", array("Fieldmap_BOLD_4_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD_number_complete_scans", array("Fieldmap_BOLD_number_complete_scans{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD1_order", array("Fieldmap_BOLD1_order{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD2_order", array("Fieldmap_BOLD2_order{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD3_order", array("Fieldmap_BOLD3_order{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD4_order", array("Fieldmap_BOLD4_order{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD_Comments", array("Fieldmap_BOLD_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_BOLD_Comments_status", array("Fieldmap_BOLD_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_Scan_done", array("BOLD_Encoding_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_Scan_done_date", array("BOLD_Encoding_Enrollment_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_Scan_done_date_status", array("BOLD_Encoding_Enrollment_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_number_attempts", array("BOLD_Encoding_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_Comments", array("BOLD_Encoding_Enrollment_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_Comments_status", array("BOLD_Encoding_Enrollment_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_physiological_data1_file_name", array("BOLD_Encoding_Enrollment_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_physiological_data2_file_name", array("BOLD_Encoding_Enrollment_physiological_data2_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_task1_file_name", array("BOLD_Encoding_Enrollment_task1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_task2_file_name", array("BOLD_Encoding_Enrollment_task2_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_Scan_done", array("BOLD_Retrieval_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_Scan_done_date", array("BOLD_Retrieval_Enrollment_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_Scan_done_date_status", array("BOLD_Retrieval_Enrollment_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_number_attempts", array("BOLD_Retrieval_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_Comments", array("BOLD_Retrieval_Enrollment_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_Comments_status", array("BOLD_Retrieval_Enrollment_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_physiological_data1_file_name", array("BOLD_Retrieval_Enrollment_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_physiological_data2_file_name", array("BOLD_Retrieval_Enrollment_physiological_data2_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_task1_file_name", array("BOLD_Retrieval_Enrollment_task1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_task2_file_name", array("BOLD_Retrieval_Enrollment_task2_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_Scan_done", array("BOLD_Resting_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_Scan_done_date", array("BOLD_Resting_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_Scan_done_date_status", array("BOLD_Resting_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_1_number_attempts", array("BOLD_Resting_1_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_2_number_attempts", array("BOLD_Resting_2_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_number_complete_scans", array("BOLD_Resting_number_complete_scans{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_Comments", array("BOLD_Resting_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_Comments_status", array("BOLD_Resting_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data1_file_name", array("BOLD_Resting_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data2_file_name", array("BOLD_Resting_physiological_data2_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data3_file_name", array("BOLD_Resting_physiological_data3_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data4_file_name", array("BOLD_Resting_physiological_data4_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Scan_done", array("BOLD_Encoding_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Scan_done_date", array("BOLD_Encoding_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Scan_done_date_status", array("BOLD_Encoding_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_number_attempts", array("BOLD_Encoding_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Comments", array("BOLD_Encoding_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Comments_status", array("BOLD_Encoding_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_physiological_data1_file_name", array("BOLD_Encoding_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_physiological_data2_file_name", array("BOLD_Encoding_physiological_data2_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_task1_file_name", array("BOLD_Encoding_task1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_task2_file_name", array("BOLD_Encoding_task2_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done", array("GRE_T2_star_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done_date", array("GRE_T2_star_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done_date_status", array("GRE_T2_star_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_number_attempts", array("GRE_T2_star_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Comments", array("GRE_T2_star_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Comments_status", array("GRE_T2_star_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_TI_Scan_done", array("High_res_T1W_TI_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_TI_Scan_done_date", array("High_res_T1W_TI_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_TI_Scan_done_date_status", array("High_res_T1W_TI_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_TI_number_attempts", array("High_res_T1W_TI_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_TI_Comments", array("High_res_T1W_TI_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_TI_Comments_status", array("High_res_T1W_TI_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_Scan_done", array("High_res_T1W_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_Scan_done_date", array("High_res_T1W_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_Scan_done_date_status", array("High_res_T1W_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_number_attempts", array("High_res_T1W_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_Comments", array("High_res_T1W_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T1W_Comments_status", array("High_res_T1W_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Scan_done", array("BOLD_Retrieval_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Scan_done_date", array("BOLD_Retrieval_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Scan_done_date_status", array("BOLD_Retrieval_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_number_attempts", array("BOLD_Retrieval_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Comments", array("BOLD_Retrieval_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Comments_status", array("BOLD_Retrieval_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_physiological_data1_file_name", array("BOLD_Retrieval_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_physiological_data2_file_name", array("BOLD_Retrieval_physiological_data2_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_task1_file_name", array("BOLD_Retrieval_task1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_task2_file_name", array("BOLD_Retrieval_task2_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("ASL_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("ASL_Scan_done_date", array("ASL_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("ASL_Scan_done_date_status", array("ASL_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("ASL_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("ASL_Comments", array("ASL_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("ASL_Comments_status", array("ASL_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("ASL_physiological_data1_file_name", array("ASL_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("coordinate_system", array("coordinate_system{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("normalization", array("normalization{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_physiological_data1_file_type", array("BOLD_Encoding_Enrollment_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_physiological_data2_file_type", array("BOLD_Encoding_Enrollment_physiological_data2_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_task1_file_type", array("BOLD_Encoding_Enrollment_task1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_task2_file_type", array("BOLD_Encoding_Enrollment_task2_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_physiological_data1_file_type", array("BOLD_Retrieval_Enrollment_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_physiological_data2_file_type", array("BOLD_Retrieval_Enrollment_physiological_data2_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_task1_file_type", array("BOLD_Retrieval_Enrollment_task1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_task2_file_type", array("BOLD_Retrieval_Enrollment_task2_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data1_file_type", array("BOLD_Resting_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data2_file_type", array("BOLD_Resting_physiological_data2_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data3_file_type", array("BOLD_Resting_physiological_data3_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data4_file_type", array("BOLD_Resting_physiological_data4_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_physiological_data1_file_type", array("BOLD_Encoding_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_physiological_data2_file_type", array("BOLD_Encoding_physiological_data2_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_task1_file_type", array("BOLD_Encoding_task1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_task2_file_type", array("BOLD_Encoding_task2_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_physiological_data1_file_type", array("BOLD_Retrieval_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_physiological_data2_file_type", array("BOLD_Retrieval_physiological_data2_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_task1_file_type", array("BOLD_Retrieval_task1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_task2_file_type", array("BOLD_Retrieval_task2_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("ASL_physiological_data1_file_type", array("ASL_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_physiological_data1_data_dir", array("BOLD_Encoding_Enrollment_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_physiological_data2_data_dir", array("BOLD_Encoding_Enrollment_physiological_data2_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_task1_data_dir", array("BOLD_Encoding_Enrollment_task1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_Enrollment_task2_data_dir", array("BOLD_Encoding_Enrollment_task2_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_physiological_data1_data_dir", array("BOLD_Retrieval_Enrollment_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_physiological_data2_data_dir", array("BOLD_Retrieval_Enrollment_physiological_data2_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_task1_data_dir", array("BOLD_Retrieval_Enrollment_task1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_Enrollment_task2_data_dir", array("BOLD_Retrieval_Enrollment_task2_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data1_data_dir", array("BOLD_Resting_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data2_data_dir", array("BOLD_Resting_physiological_data2_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data3_data_dir", array("BOLD_Resting_physiological_data3_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Resting_physiological_data4_data_dir", array("BOLD_Resting_physiological_data4_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_physiological_data1_data_dir", array("BOLD_Encoding_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_physiological_data2_data_dir", array("BOLD_Encoding_physiological_data2_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_task1_data_dir", array("BOLD_Encoding_task1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Encoding_task2_data_dir", array("BOLD_Encoding_task2_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_physiological_data1_data_dir", array("BOLD_Retrieval_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_physiological_data2_data_dir", array("BOLD_Retrieval_physiological_data2_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_task1_data_dir", array("BOLD_Retrieval_task1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("BOLD_Retrieval_task2_data_dir", array("BOLD_Retrieval_task2_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("ASL_physiological_data1_data_dir", array("ASL_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("session_attempts", array("session_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("session_attempts_comments", array("session_attempts_comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("session_attempts_comments_status", array("session_attempts_comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("general_comments", array("general_comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_Scan_done_50mm", array("T1_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_Scan_done_50mm_date", array("T1_Scan_done_50mm_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_Scan_done_50mm_date_status", array("T1_Scan_done_50mm_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_number_attempts_50mm", array("T1_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_Comments_50mm", array("T1_Comments_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("T1_Comments_50mm_status", array("T1_Comments_50mm_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_Scan_done_50mm", array("FLAIR_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_Scan_done_50mm_date", array("FLAIR_Scan_done_50mm_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_Scan_done_50mm_date_status", array("FLAIR_Scan_done_50mm_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_number_attempts_50mm", array("FLAIR_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_Comments_50mm", array("FLAIR_Comments_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("FLAIR_Comments_50mm_status", array("FLAIR_Comments_50mm_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done_50mm", array("GRE_T2_star_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done_50mm_date", array("GRE_T2_star_Scan_done_50mm_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done_50mm_date_status", array("GRE_T2_star_Scan_done_50mm_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_number_attempts_50mm", array("GRE_T2_star_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Comments_50mm", array("GRE_T2_star_Comments_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Comments_50mm_status", array("GRE_T2_star_Comments_50mm_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done_104mm", array("GRE_T2_star_Scan_done_104mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done_104mm_date", array("GRE_T2_star_Scan_done_104mm_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done_104mm_date_status", array("GRE_T2_star_Scan_done_104mm_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_number_attempts_104mm", array("GRE_T2_star_number_attempts_104mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Comments_104mm", array("GRE_T2_star_Comments_104mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Comments_104mm_status", array("GRE_T2_star_Comments_104mm_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done_104mm_50mm", array("GRE_T2_star_Scan_done_104mm_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done_104mm_50mm_date", array("GRE_T2_star_Scan_done_104mm_50mm_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Scan_done_104mm_50mm_date_status", array("GRE_T2_star_Scan_done_104mm_50mm_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_number_attempts_104mm_50mm", array("GRE_T2_star_number_attempts_104mm_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Comments_104mm_50mm", array("GRE_T2_star_Comments_104mm_50mm{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("GRE_T2_star_Comments_104mm_50mm_status", array("GRE_T2_star_Comments_104mm_50mm_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b0_Scan_done", array("DTI20_b0_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b0_Scan_done_date", array("DTI20_b0_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b0_Scan_done_date_status", array("DTI20_b0_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b0_number_attempts", array("DTI20_b0_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b0_Comments", array("DTI20_b0_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b0_Comments_status", array("DTI20_b0_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b2000_Scan_done", array("DTI20_b2000_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b2000_Scan_done_date", array("DTI20_b2000_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b2000_Scan_done_date_status", array("DTI20_b2000_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b2000_number_attempts", array("DTI20_b2000_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b2000_Comments", array("DTI20_b2000_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b2000_Comments_status", array("DTI20_b2000_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b3000_Scan_done", array("DTI20_b3000_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b3000_Scan_done_date", array("DTI20_b3000_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b3000_Scan_done_date_status", array("DTI20_b3000_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b3000_number_attempts", array("DTI20_b3000_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b3000_Comments", array("DTI20_b3000_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("DTI20_b3000_Comments_status", array("DTI20_b3000_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_Scan_done", array("Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_Scan_done_date", array("Calibrated_fMRI_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_Scan_done_date_status", array("Calibrated_fMRI_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_number_attempts", array("Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_Comments", array("Calibrated_fMRI_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_Comments_status", array("Calibrated_fMRI_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_asleep", array("Calibrated_fMRI_asleep{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_sample_line", array("Calibrated_fMRI_sample_line{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_sample_line_status", array("Calibrated_fMRI_sample_line_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_mask", array("Calibrated_fMRI_mask{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_mask_status", array("Calibrated_fMRI_mask_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_medical_air", array("Calibrated_fMRI_medical_air{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_medical_air_status", array("Calibrated_fMRI_medical_air_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_50_O2", array("Calibrated_fMRI_50_O2{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_50_O2_status", array("Calibrated_fMRI_50_O2_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_5_CO2", array("Calibrated_fMRI_5_CO2{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_5_CO2_status", array("Calibrated_fMRI_5_CO2_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_physiological_data1_file_name", array("Calibrated_fMRI_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_physiological_data2_file_name", array("Calibrated_fMRI_physiological_data2_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_physiological_data1_file_type", array("Calibrated_fMRI_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_physiological_data2_file_type", array("Calibrated_fMRI_physiological_data2_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_physiological_data1_data_dir", array("Calibrated_fMRI_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Calibrated_fMRI_physiological_data2_data_dir", array("Calibrated_fMRI_physiological_data2_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_Calibrated_fMRI_Scan_done", array("Fieldmap_Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_Calibrated_fMRI_Scan_done_date", array("Fieldmap_Calibrated_fMRI_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_Calibrated_fMRI_Scan_done_date_status", array("Fieldmap_Calibrated_fMRI_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_Calibrated_fMRI_number_attempts", array("Fieldmap_Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_Calibrated_fMRI_Comments", array("Fieldmap_Calibrated_fMRI_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Fieldmap_Calibrated_fMRI_Comments_status", array("Fieldmap_Calibrated_fMRI_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("coil_selection", array("coil_selection{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("MP2RAGE_Scan_done", array("MP2RAGE_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("MP2RAGE_Scan_done_date", array("MP2RAGE_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("MP2RAGE_Scan_done_date_status", array("MP2RAGE_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("MP2RAGE_number_attempts", array("MP2RAGE_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("MP2RAGE_Comments", array("MP2RAGE_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("MP2RAGE_Comments_status", array("MP2RAGE_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T2_Scan_done", array("High_res_T2_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T2_Scan_done_date", array("High_res_T2_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T2_Scan_done_date_status", array("High_res_T2_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T2_number_attempts", array("High_res_T2_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T2_Comments", array("High_res_T2_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("High_res_T2_Comments_status", array("High_res_T2_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Multi_echo_T2_Scan_done", array("Multi_echo_T2_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Multi_echo_T2_Scan_done_date", array("Multi_echo_T2_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Multi_echo_T2_Scan_done_date_status", array("Multi_echo_T2_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Multi_echo_T2_number_attempts", array("Multi_echo_T2_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Multi_echo_T2_Comments", array("Multi_echo_T2_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("Multi_echo_T2_Comments_status", array("Multi_echo_T2_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_AP_Scan_done", array("msDWI_b0_AP_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_AP_Scan_done_date", array("msDWI_b0_AP_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_AP_Scan_done_date_status", array("msDWI_b0_AP_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_AP_number_attempts", array("msDWI_b0_AP_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_AP_Comments", array("msDWI_b0_AP_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_AP_Comments_status", array("msDWI_b0_AP_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_AP_physiological_data1_file_name", array("msDWI_b0_AP_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_AP_physiological_data1_file_type", array("msDWI_b0_AP_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_AP_physiological_data1_data_dir", array("msDWI_b0_AP_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_PA_Scan_done", array("msDWI_b0_PA_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_PA_Scan_done_date", array("msDWI_b0_PA_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_PA_Scan_done_date_status", array("msDWI_b0_PA_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_PA_number_attempts", array("msDWI_b0_PA_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_PA_Comments", array("msDWI_b0_PA_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_PA_Comments_status", array("msDWI_b0_PA_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_PA_physiological_data1_file_name", array("msDWI_b0_PA_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_PA_physiological_data1_file_type", array("msDWI_b0_PA_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b0_PA_physiological_data1_data_dir", array("msDWI_b0_PA_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_AP_Scan_done", array("msDWI_b1000_AP_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_AP_Scan_done_date", array("msDWI_b1000_AP_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_AP_Scan_done_date_status", array("msDWI_b1000_AP_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_AP_number_attempts", array("msDWI_b1000_AP_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_AP_Comments", array("msDWI_b1000_AP_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_AP_Comments_status", array("msDWI_b1000_AP_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_AP_physiological_data1_file_name", array("msDWI_b1000_AP_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_AP_physiological_data1_file_type", array("msDWI_b1000_AP_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_AP_physiological_data1_data_dir", array("msDWI_b1000_AP_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_PA_Scan_done", array("msDWI_b1000_PA_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_PA_Scan_done_date", array("msDWI_b1000_PA_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_PA_Scan_done_date_status", array("msDWI_b1000_PA_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_PA_number_attempts", array("msDWI_b1000_PA_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_PA_Comments", array("msDWI_b1000_PA_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_PA_Comments_status", array("msDWI_b1000_PA_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_PA_physiological_data1_file_name", array("msDWI_b1000_PA_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_PA_physiological_data1_file_type", array("msDWI_b1000_PA_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b1000_PA_physiological_data1_data_dir", array("msDWI_b1000_PA_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_AP_Scan_done", array("msDWI_b2000_AP_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_AP_Scan_done_date", array("msDWI_b2000_AP_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_AP_Scan_done_date_status", array("msDWI_b2000_AP_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_AP_number_attempts", array("msDWI_b2000_AP_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_AP_Comments", array("msDWI_b2000_AP_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_AP_Comments_status", array("msDWI_b2000_AP_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_AP_physiological_data1_file_name", array("msDWI_b2000_AP_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_AP_physiological_data1_file_type", array("msDWI_b2000_AP_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_AP_physiological_data1_data_dir", array("msDWI_b2000_AP_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_PA_Scan_done", array("msDWI_b2000_PA_Scan_done{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_PA_Scan_done_date", array("msDWI_b2000_PA_Scan_done_date{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_PA_Scan_done_date_status", array("msDWI_b2000_PA_Scan_done_date_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_PA_number_attempts", array("msDWI_b2000_PA_number_attempts{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_PA_Comments", array("msDWI_b2000_PA_Comments{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_PA_Comments_status", array("msDWI_b2000_PA_Comments_status{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_PA_physiological_data1_file_name", array("msDWI_b2000_PA_physiological_data1_file_name{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_PA_physiological_data1_file_type", array("msDWI_b2000_PA_physiological_data1_file_type{@}=={@}NEVER_REQUIRED"));
$this->XINRegisterRule("msDWI_b2000_PA_physiological_data1_data_dir", array("msDWI_b2000_PA_physiological_data1_data_dir{@}=={@}NEVER_REQUIRED"));
/*
        // Exclusions
        // EN00
        if (preg_match('/EN/', $this->visitLabel)) {
            $this->XINRegisterRule("ASL_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("ASL_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_2_Scan_done", array("T1_2_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_2_number_attempts", array("T1_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_Scan_done_50mm", array("T1_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_number_attempts_50mm", array("T1_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_Scan_done", array("High_res_T1W_TI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_number_attempts", array("High_res_T1W_TI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_Scan_done", array("High_res_T1W_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_number_attempts", array("High_res_T1W_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_Scan_done", array("Fieldmap_BOLD_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_1_number_attempts", array("Fieldmap_BOLD_1_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_2_number_attempts", array("Fieldmap_BOLD_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_3_number_attempts", array("Fieldmap_BOLD_3_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_Scan_done", array("BOLD_Resting_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_1_number_attempts", array("BOLD_Resting_1_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_2_number_attempts", array("BOLD_Resting_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_Scan_done_50mm", array("FLAIR_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_number_attempts_50mm", array("FLAIR_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done", array("GRE_T2_star_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts", array("GRE_T2_star_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_50mm", array("GRE_T2_star_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_50mm", array("GRE_T2_star_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm", array("GRE_T2_star_Scan_done_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm", array("GRE_T2_star_number_attempts_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm_50mm", array("GRE_T2_star_Scan_done_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm_50mm", array("GRE_T2_star_number_attempts_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_Scan_done", array("DTI20_b0_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_number_attempts", array("DTI20_b0_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_Scan_done", array("DTI20_b2000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_number_attempts", array("DTI20_b2000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_Scan_done", array("DTI20_b3000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_number_attempts", array("DTI20_b3000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Scan_done", array("BOLD_Encoding_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_number_attempts", array("BOLD_Encoding_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Scan_done", array("BOLD_Retrieval_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_number_attempts", array("BOLD_Retrieval_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_Scan_done", array("Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_number_attempts", array("Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_asleep", array("Calibrated_fMRI_asleep{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_Scan_done", array("Fieldmap_Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_number_attempts", array("Fieldmap_Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));

            if ($coil_selection == '12ch') {
                $this->XINRegisterRule("Multi_echo_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("Multi_echo_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            } elseif ($coil_selection == '32ch') {
                $this->XINRegisterRule("BOLD_Encoding_Enrollment_Scan_done", array("BOLD_Encoding_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("BOLD_Encoding_Enrollment_number_attempts", array("BOLD_Encoding_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("BOLD_Retrieval_Enrollment_Scan_done", array("BOLD_Retrieval_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("BOLD_Retrieval_Enrollment_number_attempts", array("BOLD_Retrieval_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            }
        }

        // BL || FU12 || FU03
        if (preg_match('/BL/', $this->visitLabel) || preg_match('/FU12/', $this->visitLabel) || preg_match('/FU03/', $this->visitLabel)) {
            $this->XINRegisterRule("T1_2_Scan_done", array("T1_2_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_2_number_attempts", array("T1_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_Scan_done_50mm", array("T1_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_number_attempts_50mm", array("T1_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_Scan_done", array("High_res_T1W_TI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_number_attempts", array("High_res_T1W_TI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_Scan_done", array("High_res_T1W_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_number_attempts", array("High_res_T1W_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_Scan_done", array("FLAIR_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_number_attempts", array("FLAIR_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_Scan_done_50mm", array("FLAIR_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_number_attempts_50mm", array("FLAIR_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_50mm", array("GRE_T2_star_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_50mm", array("GRE_T2_star_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm", array("GRE_T2_star_Scan_done_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm", array("GRE_T2_star_number_attempts_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm_50mm", array("GRE_T2_star_Scan_done_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm_50mm", array("GRE_T2_star_number_attempts_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_DTI_Scan_done", array("Fieldmap_DTI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_DTI_1_number_attempts", array("Fieldmap_DTI_1_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_DTI_2_number_attempts", array("Fieldmap_DTI_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI64_Scan_done", array("DTI64_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI64_number_attempts", array("DTI64_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_Scan_done", array("DTI20_b0_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_number_attempts", array("DTI20_b0_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_Scan_done", array("DTI20_b2000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_number_attempts", array("DTI20_b2000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_Scan_done", array("DTI20_b3000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_number_attempts", array("DTI20_b3000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_Scan_done", array("BOLD_Encoding_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_number_attempts", array("BOLD_Encoding_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_Scan_done", array("BOLD_Retrieval_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_number_attempts", array("BOLD_Retrieval_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_Scan_done", array("Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_number_attempts", array("Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_asleep", array("Calibrated_fMRI_asleep{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_Scan_done", array("Fieldmap_Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_number_attempts", array("Fieldmap_Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));

            if ($coil_selection == '12ch') {
                $this->XINRegisterRule("High_res_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("High_res_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("MP2RAGE_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("MP2RAGE_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            } elseif ($coil_selection == '32ch') {
                $this->XINRegisterRule("Fieldmap_BOLD_3_number_attempts", array("Fieldmap_BOLD_3_number_attempts{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("BOLD_Encoding_Scan_done", array("BOLD_Encoding_Scan_done{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("BOLD_Encoding_number_attempts", array("BOLD_Encoding_number_attempts{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("BOLD_Retrieval_Scan_done", array("BOLD_Retrieval_Scan_done{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("BOLD_Retrieval_number_attempts", array("BOLD_Retrieval_number_attempts{@}=={@}NEVER_REQUIRED"));
            }
        }

        // FU24 || FU48
        if (preg_match('/FU24/', $this->visitLabel) || preg_match('/FU48/', $this->visitLabel)) {
            $this->XINRegisterRule("T1_Scan_done_50mm", array("T1_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_number_attempts_50mm", array("T1_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_Scan_done", array("High_res_T1W_TI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_number_attempts", array("High_res_T1W_TI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_Scan_done", array("High_res_T1W_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_number_attempts", array("High_res_T1W_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_Scan_done_50mm", array("FLAIR_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_number_attempts_50mm", array("FLAIR_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_50mm", array("GRE_T2_star_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_50mm", array("GRE_T2_star_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm", array("GRE_T2_star_Scan_done_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm", array("GRE_T2_star_number_attempts_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm_50mm", array("GRE_T2_star_Scan_done_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm_50mm", array("GRE_T2_star_number_attempts_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_Scan_done", array("DTI20_b0_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_number_attempts", array("DTI20_b0_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_Scan_done", array("DTI20_b2000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_number_attempts", array("DTI20_b2000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_Scan_done", array("DTI20_b3000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_number_attempts", array("DTI20_b3000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_Scan_done", array("BOLD_Encoding_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_number_attempts", array("BOLD_Encoding_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_Scan_done", array("BOLD_Retrieval_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_number_attempts", array("BOLD_Retrieval_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_Scan_done", array("Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_number_attempts", array("Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_asleep", array("Calibrated_fMRI_asleep{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_Scan_done", array("Fieldmap_Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_number_attempts", array("Fieldmap_Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
        }

        // FU36 || FU60
        if (preg_match('/FU36/', $this->visitLabel) || preg_match('/FU60/', $this->visitLabel)) {
            $db =& Database::singleton();
            $date_taken = $db->pselectOne("SELECT Date_taken FROM ".$this->table." WHERE CommentID='".$this->getCommentID()."'",array());
            $may102016 = '2016-05-10';
            if (strtotime($date_taken) <= strtotime($may102016)) {
                $this->XINRegisterRule("ASL_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
                $this->XINRegisterRule("ASL_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            }
            $this->XINRegisterRule("T1_Scan_done_50mm", array("T1_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_number_attempts_50mm", array("T1_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_Scan_done", array("High_res_T1W_TI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_number_attempts", array("High_res_T1W_TI_number_attempts{@}=={@}NEVER_REQUIRED"));        
            $this->XINRegisterRule("High_res_T1W_Scan_done", array("High_res_T1W_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_number_attempts", array("High_res_T1W_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_3_number_attempts", array("Fieldmap_BOLD_3_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_Scan_done_50mm", array("FLAIR_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_number_attempts_50mm", array("FLAIR_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_50mm", array("GRE_T2_star_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_50mm", array("GRE_T2_star_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm", array("GRE_T2_star_Scan_done_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm", array("GRE_T2_star_number_attempts_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm_50mm", array("GRE_T2_star_Scan_done_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm_50mm", array("GRE_T2_star_number_attempts_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_Scan_done", array("DTI20_b0_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_number_attempts", array("DTI20_b0_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_Scan_done", array("DTI20_b2000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_number_attempts", array("DTI20_b2000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_Scan_done", array("DTI20_b3000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_number_attempts", array("DTI20_b3000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_Scan_done", array("BOLD_Encoding_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_number_attempts", array("BOLD_Encoding_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_Scan_done", array("BOLD_Retrieval_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_number_attempts", array("BOLD_Retrieval_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Scan_done", array("BOLD_Encoding_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_number_attempts", array("BOLD_Encoding_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Scan_done", array("BOLD_Retrieval_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_number_attempts", array("BOLD_Retrieval_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));            
            $this->XINRegisterRule("msDWI_b0_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
        }


        // POIWA00
        if (preg_match('/POIWA00/', $this->visitLabel)) {
            $this->XINRegisterRule("ASL_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("ASL_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_2_Scan_done", array("T1_2_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_2_number_attempts", array("T1_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_Scan_done_50mm", array("T1_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_number_attempts_50mm", array("T1_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_Scan_done", array("High_res_T1W_TI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_number_attempts", array("High_res_T1W_TI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_Scan_done", array("High_res_T1W_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_number_attempts", array("High_res_T1W_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_Scan_done", array("Fieldmap_BOLD_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_1_number_attempts", array("Fieldmap_BOLD_1_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_2_number_attempts", array("Fieldmap_BOLD_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_3_number_attempts", array("Fieldmap_BOLD_3_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_Scan_done", array("BOLD_Resting_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_1_number_attempts", array("BOLD_Resting_1_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_2_number_attempts", array("BOLD_Resting_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_Scan_done", array("BOLD_Encoding_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_number_attempts", array("BOLD_Encoding_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_Scan_done", array("BOLD_Retrieval_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_number_attempts", array("BOLD_Retrieval_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Scan_done", array("BOLD_Encoding_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_number_attempts", array("BOLD_Encoding_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Scan_done", array("BOLD_Retrieval_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_number_attempts", array("BOLD_Retrieval_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_Scan_done_50mm", array("FLAIR_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_number_attempts_50mm", array("FLAIR_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done", array("GRE_T2_star_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts", array("GRE_T2_star_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_50mm", array("GRE_T2_star_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_50mm", array("GRE_T2_star_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm", array("GRE_T2_star_Scan_done_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm", array("GRE_T2_star_number_attempts_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm_50mm", array("GRE_T2_star_Scan_done_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm_50mm", array("GRE_T2_star_number_attempts_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_DTI_Scan_done", array("Fieldmap_DTI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_DTI_1_number_attempts", array("Fieldmap_DTI_1_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_DTI_2_number_attempts", array("Fieldmap_DTI_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI64_Scan_done", array("DTI64_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI64_number_attempts", array("DTI64_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_Scan_done", array("DTI20_b0_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_number_attempts", array("DTI20_b0_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_Scan_done", array("DTI20_b2000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_number_attempts", array("DTI20_b2000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_Scan_done", array("DTI20_b3000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_number_attempts", array("DTI20_b3000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_Scan_done", array("Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_number_attempts", array("Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_asleep", array("Calibrated_fMRI_asleep{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_Scan_done", array("Fieldmap_Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_number_attempts", array("Fieldmap_Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
        }

        // living_phantom
        if (preg_match('/living_phantom/', $this->visitLabel)) {
            $this->XINRegisterRule("T1_2_Scan_done", array("T1_2_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_2_number_attempts", array("T1_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_Scan_done_50mm", array("T1_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_number_attempts_50mm", array("T1_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_Scan_done", array("High_res_T1W_TI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_number_attempts", array("High_res_T1W_TI_number_attempts{@}=={@}NEVER_REQUIRED"));        
            $this->XINRegisterRule("High_res_T1W_Scan_done", array("High_res_T1W_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_number_attempts", array("High_res_T1W_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_Scan_done", array("BOLD_Resting_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_1_number_attempts", array("BOLD_Resting_1_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_2_number_attempts", array("BOLD_Resting_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_Scan_done_50mm", array("FLAIR_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("FLAIR_number_attempts_50mm", array("FLAIR_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done", array("GRE_T2_star_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts", array("GRE_T2_star_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_50mm", array("GRE_T2_star_Scan_done_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_50mm", array("GRE_T2_star_number_attempts_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm", array("GRE_T2_star_Scan_done_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm", array("GRE_T2_star_number_attempts_104mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_Scan_done_104mm_50mm", array("GRE_T2_star_Scan_done_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("GRE_T2_star_number_attempts_104mm_50mm", array("GRE_T2_star_number_attempts_104mm_50mm{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_Scan_done", array("BOLD_Encoding_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_number_attempts", array("BOLD_Encoding_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_Scan_done", array("BOLD_Retrieval_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_number_attempts", array("BOLD_Retrieval_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Scan_done", array("BOLD_Encoding_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_number_attempts", array("BOLD_Encoding_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Scan_done", array("BOLD_Retrieval_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_number_attempts", array("BOLD_Retrieval_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_Scan_done", array("Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_number_attempts", array("Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_asleep", array("Calibrated_fMRI_asleep{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_Scan_done", array("Fieldmap_Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_number_attempts", array("Fieldmap_Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
        }

        // lego_phantom
        if (preg_match('/lego_phantom/', $this->visitLabel)) {
            $this->XINRegisterRule("ASL_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("ASL_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_2_Scan_done", array("T1_2_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("T1_2_number_attempts", array("T1_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_Scan_done", array("High_res_T1W_TI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_TI_number_attempts", array("High_res_T1W_TI_number_attempts{@}=={@}NEVER_REQUIRED"));        
            $this->XINRegisterRule("High_res_T1W_Scan_done", array("High_res_T1W_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T1W_number_attempts", array("High_res_T1W_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_Scan_done", array("Fieldmap_BOLD_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_1_number_attempts", array("Fieldmap_BOLD_1_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_2_number_attempts", array("Fieldmap_BOLD_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_BOLD_3_number_attempts", array("Fieldmap_BOLD_3_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_Scan_done", array("BOLD_Resting_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_1_number_attempts", array("BOLD_Resting_1_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Resting_2_number_attempts", array("BOLD_Resting_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_DTI_Scan_done", array("Fieldmap_DTI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_DTI_1_number_attempts", array("Fieldmap_DTI_1_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_DTI_2_number_attempts", array("Fieldmap_DTI_2_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI64_Scan_done", array("DTI64_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI64_number_attempts", array("DTI64_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_Scan_done", array("DTI20_b0_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b0_number_attempts", array("DTI20_b0_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_Scan_done", array("DTI20_b2000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b2000_number_attempts", array("DTI20_b2000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_Scan_done", array("DTI20_b3000_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("DTI20_b3000_number_attempts", array("DTI20_b3000_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_Scan_done", array("BOLD_Encoding_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Enrollment_number_attempts", array("BOLD_Encoding_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_Scan_done", array("BOLD_Retrieval_Enrollment_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Enrollment_number_attempts", array("BOLD_Retrieval_Enrollment_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_Scan_done", array("BOLD_Encoding_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Encoding_number_attempts", array("BOLD_Encoding_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_Scan_done", array("BOLD_Retrieval_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("BOLD_Retrieval_number_attempts", array("BOLD_Retrieval_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_Scan_done", array("Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_number_attempts", array("Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Calibrated_fMRI_asleep", array("Calibrated_fMRI_asleep{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_Scan_done", array("Fieldmap_Calibrated_fMRI_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Fieldmap_Calibrated_fMRI_number_attempts", array("Fieldmap_Calibrated_fMRI_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("MP2RAGE_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("High_res_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("Multi_echo_T2_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));            
            $this->XINRegisterRule("msDWI_b0_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b0_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b1000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_AP_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_Scan_done", array("ASL_Scan_done{@}=={@}NEVER_REQUIRED"));
            $this->XINRegisterRule("msDWI_b2000_PA_number_attempts", array("ASL_number_attempts{@}=={@}NEVER_REQUIRED"));
        }

        // YNG/MCI/CTL
        if (!(preg_match('/YNGBL00/', $this->visitLabel) || preg_match('/MCIBL00/', $this->visitLabel) || preg_match('/CTLBL00/', $this->visitLabel))) {
            $this->XINRegisterRule("Fieldmap_BOLD_4_number_attempts", array("Fieldmap_BOLD_4_number_attempts{@}=={@}NEVER_REQUIRED"));
        }
*/
    }

    //ASL
    function _page2(){

        $this->form->addElement('header', null, 'ASL');
        $this->form->addElement('static', null, 'USER: ep2d_pcasl_UI_PHC');
        $this->form->addElement('select', 'ASL_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('ASL_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('ASL_Scan_done_date', array('ASL_Scan_done{@}=={@}Complete|Partial', 'ASL_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'ASL_Scan_done_date_group');
        $this->XINRegisterRule('ASL_Scan_done_date_status', array('ASL_Scan_done{@}=={@}Complete|Partial', 'ASL_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'ASL_Scan_done_date_group');
        $this->form->addElement('select', "ASL_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('ASL_Comments', 'Comments', array('ASL_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'ASL_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'ASL_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');

        $this->rules();

    }

    //T1
    function _page3(){

        $this->form->addElement('header', null, 'T1W ADNI');
        $this->form->addElement('static', null, 'SIEMENS: tfl');
        $this->form->addElement('static', null, '<b>Centered</b>');
        $this->form->addElement('static', null, '<b>Scan 1</b>');
        $this->form->addElement('select', 'T1_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('T1_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('T1_Scan_done_date', array('T1_Scan_done{@}=={@}Complete|Partial', 'T1_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'T1_Scan_done_date_group');
        $this->XINRegisterRule('T1_Scan_done_date_status', array('T1_Scan_done{@}=={@}Complete|Partial', 'T1_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'T1_Scan_done_date_group');
        $this->form->addElement("select", "T1_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('T1_Comments', 'Comments', array('T1_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('static', null, '<b>Scan 2</b>');
        $this->form->addElement('select', 'T1_2_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('T1_2_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('T1_2_Scan_done_date', array('T1_2_Scan_done{@}=={@}Complete|Partial', 'T1_2_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'T1_2_Scan_done_date_group');
        $this->XINRegisterRule('T1_2_Scan_done_date_status', array('T1_2_Scan_done{@}=={@}Complete|Partial', 'T1_2_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'T1_2_Scan_done_date_group');
        $this->form->addElement("select", "T1_2_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('T1_2_Comments', 'Comments', array('T1_2_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('static', null, '<b>+50mm</b>');
        $this->form->addElement('select', 'T1_Scan_done_50mm', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('T1_Scan_done_50mm', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('T1_Scan_done_50mm_date', array('T1_Scan_done_50mm{@}=={@}Complete|Partial', 'T1_Scan_done_50mm_date_status{@}=={@}'), 'Required if sequence was acquired', 'T1_Scan_done_50mm_date_group');
        $this->XINRegisterRule('T1_Scan_done_50mm_date_status', array('T1_Scan_done_50mm{@}=={@}Complete|Partial', 'T1_Scan_done_50mm_date{@}=={@}'), 'Required if sequence was acquired', 'T1_Scan_done_50mm_date_group');
        $this->form->addElement("select", "T1_number_attempts_50mm", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('T1_Comments_50mm', 'Comments', array('T1_Comments_50mm{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('header', null, 'High res. T1W (TI 900)');
        $this->form->addElement('static', null, 'SIEMENS: tfl');
        $this->form->addElement('select', 'High_res_T1W_TI_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('High_res_T1W_TI_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('High_res_T1W_TI_Scan_done_date', array('High_res_T1W_TI_Scan_done{@}=={@}Complete|Partial', 'High_res_T1W_TI_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'High_res_T1W_TI_Scan_done_date_group');
        $this->XINRegisterRule('High_res_T1W_TI_Scan_done_date_status', array('High_res_T1W_TI_Scan_done{@}=={@}Complete|Partial', 'High_res_T1W_TI_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'High_res_T1W_TI_Scan_done_date_group');
        $this->form->addElement('select', "High_res_T1W_TI_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('High_res_T1W_TI_Comments', 'Comments', array('High_res_T1W_TI_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('header', null, 'High res. T1W (no TI)');
        $this->form->addElement('static', null, 'SIEMENS: tfl');
        $this->form->addElement('select', 'High_res_T1W_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('High_res_T1W_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('High_res_T1W_Scan_done_date', array('High_res_T1W_Scan_done{@}=={@}Complete|Partial', 'High_res_T1W_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'High_res_T1W_Scan_done_date_group');
        $this->XINRegisterRule('High_res_T1W_Scan_done_date_status', array('High_res_T1W_Scan_done{@}=={@}Complete|Partial', 'High_res_T1W_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'High_res_T1W_Scan_done_date_group');
        $this->form->addElement('select', "High_res_T1W_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('High_res_T1W_Comments', 'Comments', array('High_res_T1W_Comments{@}=={@}NEVER_REQUIRED'));

        $this->rules();

    }

    //BOLD
    function _page4(){

        $this->form->addElement('header', null, 'Fieldmap for BOLD');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff');
        $this->form->addElement('select', 'Fieldmap_BOLD_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('Fieldmap_BOLD_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('Fieldmap_BOLD_Scan_done_date', array('Fieldmap_BOLD_Scan_done{@}=={@}Complete|Partial', 'Fieldmap_BOLD_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'Fieldmap_BOLD_Scan_done_date_group');
        $this->XINRegisterRule('Fieldmap_BOLD_Scan_done_date_status', array('Fieldmap_BOLD_Scan_done{@}=={@}Complete|Partial', 'Fieldmap_BOLD_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'Fieldmap_BOLD_Scan_done_date_group');
        $this->form->addElement('select', "Fieldmap_BOLD_1_number_attempts", "Number of attempts for scan 1:", $this->oneToTen);
        $this->form->addElement('select', "Fieldmap_BOLD_2_number_attempts", "Number of attempts for scan 2:", $this->oneToTen);
        $this->form->addElement('select', "Fieldmap_BOLD_3_number_attempts", "Number of attempts for scan 3:", $this->oneToTen);
        $this->form->addElement('select', "Fieldmap_BOLD_4_number_attempts", "Number of attempts for scan 4:", $this->oneToTen);
        $this->form->addElement('select', 'Fieldmap_BOLD_number_complete_scans', 'Number of complete scans:', array(null=>"", "1"=>"1", "2"=>"2", "3"=>"3","4"=>"4","5"=>"5","6"=>"6", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule('Fieldmap_BOLD_number_complete_scans', array('Fieldmap_BOLD_Scan_done{@}=={@}Complete'), "Required if this sequence was acquired");
        $this->form->addElement('select', 'Fieldmap_BOLD1_order', 'When was the first sequence acquired?', array(null=>"", "before_resting_BOLD"=>"Before the first resting BOLD", "before_encoding_BOLD"=>"Before the encoding BOLD", "before_retrieval_BOLD"=>"Before the retrieval BOLD", "after_resting_BOLD"=>"After the second resting BOLD", "not_answered"=>"Not Answered"));
        $this->form->addElement('select', 'Fieldmap_BOLD2_order', 'When was the second sequence acquired?', array(null=>"", "before_resting_BOLD"=>"Before the first resting BOLD", "before_encoding_BOLD"=>"Before the encoding BOLD", "before_retrieval_BOLD"=>"Before the retrieval BOLD", "after_resting_BOLD"=>"After the second resting BOLD", "not_answered"=>"Not Answered"));
        $this->form->addElement('select', 'Fieldmap_BOLD3_order', 'When was the third sequence acquired?', array(null=>"", "before_resting_BOLD"=>"Before the first resting BOLD", "before_encoding_BOLD"=>"Before the encoding BOLD", "before_retrieval_BOLD"=>"Before the retrieval BOLD", "after_resting_BOLD"=>"After the second resting BOLD", "not_answered"=>"Not Answered"));
        $this->form->addElement('select', 'Fieldmap_BOLD4_order', 'When was the fourth sequence acquired?', array(null=>"", "before_resting_BOLD"=>"Before the first resting BOLD", "before_encoding_BOLD"=>"Before the encoding BOLD", "before_retrieval_BOLD"=>"Before the retrieval BOLD", "after_resting_BOLD"=>"After the second resting BOLD", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule('Fieldmap_BOLD1_order', array('Fieldmap_BOLD_number_complete_scans{@}=={@}1|2|3|4'), "Required if one or more complete scans");
        $this->XINRegisterRule('Fieldmap_BOLD2_order', array('Fieldmap_BOLD_number_complete_scans{@}=={@}2|3|4'), "Required if two or more complete scans");
        $this->XINRegisterRule('Fieldmap_BOLD3_order', array('Fieldmap_BOLD_number_complete_scans{@}=={@}3|4'), "Required if three or more complete scans");
        $this->XINRegisterRule('Fieldmap_BOLD4_order', array('Fieldmap_BOLD_number_complete_scans{@}=={@}4'), "Required if four or more complete scans");
        $this->addTextAreaElement('Fieldmap_BOLD_Comments', 'Comments', array('Fieldmap_BOLD_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('header', null, 'Resting BOLD');
        $this->form->addElement('static', null, 'SIEMENS: epd2_pace');
        $this->form->addElement('select', 'BOLD_Resting_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('BOLD_Resting_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('BOLD_Resting_Scan_done_date', array('BOLD_Resting_Scan_done{@}=={@}Complete|Partial', 'BOLD_Resting_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Resting_Scan_done_date_group');
        $this->XINRegisterRule('BOLD_Resting_Scan_done_date_status', array('BOLD_Resting_Scan_done{@}=={@}Complete|Partial', 'BOLD_Resting_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Resting_Scan_done_date_group');
        $this->form->addElement('select', "BOLD_Resting_1_number_attempts", "Number of attempts for scan 1:", $this->oneToTen);
        $this->form->addElement('select', "BOLD_Resting_2_number_attempts", "Number of attempts for scan 2:", $this->oneToTen);
        $this->form->addElement('select', 'BOLD_Resting_number_complete_scans', 'Number of complete scans:', array(""=>NULL, "1"=>"1", "2"=>"2","3"=>"3","4"=>"4", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule('BOLD_Resting_number_complete_scans', array('BOLD_Resting_Scan_done{@}=={@}Complete'), "Required if this sequence was acquired");
        $this->addTextAreaElement('BOLD_Resting_Comments', 'Comments', array('BOLD_Resting_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'BOLD_Resting_physiological_data1', 'Upload the physiological data file 1 (.acq file for first resting scan) (optional)');
        $this->form->addElement('static', 'BOLD_Resting_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Resting_physiological_data2', 'Upload the physiological data file 2 (.txt file for first resting scan) (optional)');
        $this->form->addElement('static', 'BOLD_Resting_physiological_data2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Resting_physiological_data3', 'Upload the physiological data file 3 (.acq file for second resting scan) (optional)');
        $this->form->addElement('static', 'BOLD_Resting_physiological_data3_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Resting_physiological_data4', 'Upload the physiological data file 4 (.txt file for second resting scan) (optional)');
        $this->form->addElement('static', 'BOLD_Resting_physiological_data4_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('header', null, 'Encoding BOLD (Enrolment)');
        $this->form->addElement('static', null, 'SIEMENS: epd2_pace');
        $this->form->addElement('select', 'BOLD_Encoding_Enrollment_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('BOLD_Encoding_Enrollment_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('BOLD_Encoding_Enrollment_Scan_done_date', array('BOLD_Encoding_Enrollment_Scan_done{@}=={@}Complete|Partial', 'BOLD_Encoding_Enrollment_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Encoding_Enrollment_Scan_done_date_group');
        $this->XINRegisterRule('BOLD_Encoding_Enrollment_Scan_done_date_status', array('BOLD_Encoding_Enrollment_Scan_done{@}=={@}Complete|Partial', 'BOLD_Encoding_Enrollment_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Encoding_Enrollment_Scan_done_date_group');
        $this->form->addElement('select', "BOLD_Encoding_Enrollment_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('BOLD_Encoding_Enrollment_Comments', 'Comments', array('BOLD_Encoding_Enrollment_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'BOLD_Encoding_Enrollment_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_Enrollment_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Encoding_Enrollment_physiological_data2', 'Upload the physiological data file 2 (.txt file) (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_Enrollment_physiological_data2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Encoding_Enrollment_task1', 'Upload the task file 1 (.edat2 file) (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_Enrollment_task1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Encoding_Enrollment_task2', 'Upload the task file 2 (.txt file) (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_Enrollment_task2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('header', null, 'Retrieval BOLD (Enrolment)');
        $this->form->addElement('static', null, 'SIEMENS: epd2_pace');
        $this->form->addElement('select', 'BOLD_Retrieval_Enrollment_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('BOLD_Retrieval_Enrollment_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('BOLD_Retrieval_Enrollment_Scan_done_date', array('BOLD_Retrieval_Enrollment_Scan_done{@}=={@}Complete|Partial', 'BOLD_Retrieval_Enrollment_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Retrieval_Enrollment_Scan_done_date_group');
        $this->XINRegisterRule('BOLD_Retrieval_Enrollment_Scan_done_date_status', array('BOLD_Retrieval_Enrollment_Scan_done{@}=={@}Complete|Partial', 'BOLD_Retrieval_Enrollment_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Retrieval_Enrollment_Scan_done_date_group');
        $this->form->addElement('select', "BOLD_Retrieval_Enrollment_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('BOLD_Retrieval_Enrollment_Comments', 'Comments', array('BOLD_Retrieval_Enrollment_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'BOLD_Retrieval_Enrollment_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_Enrollment_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Retrieval_Enrollment_physiological_data2', 'Upload the physiological data file 2 (.txt file) (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_Enrollment_physiological_data2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Retrieval_Enrollment_task1', 'Upload the task file 1 (.edat2 file) (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_Enrollment_task1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Retrieval_Enrollment_task2', 'Upload the task file 2 (.txt file) (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_Enrollment_task2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('header', null, 'Encoding BOLD (Not Enrolment)');
        $this->form->addElement('static', null, 'SIEMENS: epd2_pace');
        $this->form->addElement('select', 'BOLD_Encoding_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('BOLD_Encoding_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('BOLD_Encoding_Scan_done_date', array('BOLD_Encoding_Scan_done{@}=={@}Complete|Partial', 'BOLD_Encoding_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Encoding_Scan_done_date_group');
        $this->XINRegisterRule('BOLD_Encoding_Scan_done_date_status', array('BOLD_Encoding_Scan_done{@}=={@}Complete|Partial', 'BOLD_Encoding_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Encoding_Scan_done_date_group');
        $this->form->addElement('select', "BOLD_Encoding_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('BOLD_Encoding_Comments', 'Comments', array('BOLD_Encoding_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'BOLD_Encoding_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Encoding_physiological_data2', 'Upload the physiological data file 2 (.txt file) (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_physiological_data2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Encoding_task1', 'Upload the task file (.edat2 file) (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_task1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Encoding_task2', 'Upload the task file (.txt file) (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_task2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('header', null, 'Retrieval BOLD (Not Enrolment)');
        $this->form->addElement('static', null, 'SIEMENS: epd2_pace');
        $this->form->addElement('select', 'BOLD_Retrieval_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('BOLD_Retrieval_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('BOLD_Retrieval_Scan_done_date', array('BOLD_Retrieval_Scan_done{@}=={@}Complete|Partial', 'BOLD_Retrieval_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Retrieval_Scan_done_date_group');
        $this->XINRegisterRule('BOLD_Retrieval_Scan_done_date_status', array('BOLD_Retrieval_Scan_done{@}=={@}Complete|Partial', 'BOLD_Retrieval_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Retrieval_Scan_done_date_group');
        $this->form->addElement('select', "BOLD_Retrieval_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('BOLD_Retrieval_Comments', 'Comments', array('BOLD_Retrieval_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'BOLD_Retrieval_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Retrieval_physiological_data2', 'Upload the physiological data file 2 (.txt file) (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_physiological_data2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Retrieval_task1', 'Upload the task file 1 (.edat2 file) (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_task1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Retrieval_task2', 'Upload the task file 2 (.txt file) (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_task2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');

        $this->rules();

    }

    //FLAIR
    function _page5(){

        $this->form->addElement('header', null, 'FLAIR');
        $this->form->addElement('static', null, 'SIEMENS: tse');
        $this->form->addElement('static', null, '<b>Centered</b>');
        $this->form->addElement('select', 'FLAIR_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('FLAIR_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('FLAIR_Scan_done_date', array('FLAIR_Scan_done{@}=={@}Complete|Partial', 'FLAIR_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'FLAIR_Scan_done_date_group');
        $this->XINRegisterRule('FLAIR_Scan_done_date_status', array('FLAIR_Scan_done{@}=={@}Complete|Partial', 'FLAIR_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'FLAIR_Scan_done_date_group');
        $this->form->addElement('select', "FLAIR_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('FLAIR_Comments', 'Comments', array('FLAIR_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('static', null, '<b>+50mm</b>');
        $this->form->addElement('select', 'FLAIR_Scan_done_50mm', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('FLAIR_Scan_done_50mm', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('FLAIR_Scan_done_50mm_date', array('FLAIR_Scan_done_50mm{@}=={@}Complete|Partial', 'FLAIR_Scan_done_50mm_date_status{@}=={@}'), 'Required if sequence was acquired', 'FLAIR_Scan_done_50mm_date_group');
        $this->XINRegisterRule('FLAIR_Scan_done_50mm_date_status', array('FLAIR_Scan_done_50mm{@}=={@}Complete|Partial', 'FLAIR_Scan_done_50mm_date{@}=={@}'), 'Required if sequence was acquired', 'FLAIR_Scan_done_50mm_date_group');
        $this->form->addElement('select', "FLAIR_number_attempts_50mm", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('FLAIR_Comments_50mm', 'Comments', array('FLAIR_Comments_50mm{@}=={@}NEVER_REQUIRED'));

        $this->rules();

    }

    //T2
    function _page6(){

        $this->form->addElement('header', null, 'GRE T2 star');
        $this->form->addElement('static', null, 'SIEMENS: gre');
        $this->form->addElement('static', null, '<b>Centered</b>');
        $this->form->addElement('select', 'GRE_T2_star_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('GRE_T2_star_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('GRE_T2_star_Scan_done_date', array('GRE_T2_star_Scan_done{@}=={@}Complete|Partial', 'GRE_T2_star_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'GRE_T2_star_Scan_done_date_group');
        $this->XINRegisterRule('GRE_T2_star_Scan_done_date_status', array('GRE_T2_star_Scan_done{@}=={@}Complete|Partial', 'GRE_T2_star_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'GRE_T2_star_Scan_done_date_group');
        $this->form->addElement('select', "GRE_T2_star_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('GRE_T2_star_Comments', 'Comments', array('GRE_T2_star_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('static', null, '<b>+50mm</b>');
        $this->form->addElement('select', 'GRE_T2_star_Scan_done_50mm', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('GRE_T2_star_Scan_done_50mm', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('GRE_T2_star_Scan_done_50mm_date', array('GRE_T2_star_Scan_done_50mm{@}=={@}Complete|Partial', 'GRE_T2_star_Scan_done_50mm_date_status{@}=={@}'), 'Required if sequence was acquired', 'GRE_T2_star_Scan_done_50mm_date_group');
        $this->XINRegisterRule('GRE_T2_star_Scan_done_50mm_date_status', array('GRE_T2_star_Scan_done_50mm{@}=={@}Complete|Partial', 'GRE_T2_star_Scan_done_50mm_date{@}=={@}'), 'Required if sequence was acquired', 'GRE_T2_star_Scan_done_50mm_date_group');
        $this->form->addElement('select', "GRE_T2_star_number_attempts_50mm", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('GRE_T2_star_Comments_50mm', 'Comments', array('GRE_T2_star_Comments_50mm{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('header', null, 'GRE T2 star(-104mm)');
        $this->form->addElement('static', null, 'SIEMENS: gre');
        $this->form->addElement('static', null, '<b>Centered</b>');
        $this->form->addElement('select', 'GRE_T2_star_Scan_done_104mm', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('GRE_T2_star_Scan_done_104mm', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('GRE_T2_star_Scan_done_104mm_date', array('GRE_T2_star_Scan_done_104mm{@}=={@}Complete|Partial', 'GRE_T2_star_Scan_done_104mm_date_status{@}=={@}'), 'Required if sequence was acquired', 'GRE_T2_star_Scan_done_104mm_date_group');
        $this->XINRegisterRule('GRE_T2_star_Scan_done_date_104mm_status', array('GRE_T2_star_Scan_done_104mm{@}=={@}Complete|Partial', 'GRE_T2_star_Scan_done_104mm_date{@}=={@}'), 'Required if sequence was acquired', 'GRE_T2_star_Scan_done_104mm_date_group');
        $this->form->addElement('select', "GRE_T2_star_number_attempts_104mm", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('GRE_T2_star_Comments_104mm', 'Comments', array('GRE_T2_star_Comments_104mm{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('static', null, '<b>+50mm</b>');
        $this->form->addElement('select', 'GRE_T2_star_Scan_done_104mm_50mm', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('GRE_T2_star_Scan_done_104mm_50mm', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('GRE_T2_star_Scan_done_104mm_50mm_date', array('GRE_T2_star_Scan_done_104mm_50mm{@}=={@}Complete|Partial', 'GRE_T2_star_Scan_done_104mm_50mm_date_status{@}=={@}'), 'Required if sequence was acquired', 'GRE_T2_star_Scan_done_104mm_50mm_date_group');
        $this->XINRegisterRule('GRE_T2_star_Scan_done_104mm_50mm_date_status', array('GRE_T2_star_Scan_done_104mm_50mm{@}=={@}Complete|Partial', 'GRE_T2_star_Scan_done_104mm_50mm_date{@}=={@}'), 'Required if sequence was acquired', 'GRE_T2_star_Scan_done_104mm_50mm_date_group');
        $this->form->addElement('select', "GRE_T2_star_number_attempts_104mm_50mm", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('GRE_T2_star_Comments_104mm_50mm', 'Comments', array('GRE_T2_star_Comments_104mm_50mm{@}=={@}NEVER_REQUIRED'));

        $this->form->addElement('header', null, 'Multi-echo T2*');
        $this->form->addElement('static', null, 'SIEMENS: gre');
        $this->form->addElement('select', 'Multi_echo_T2_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('Multi_echo_T2_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('Multi_echo_T2_Scan_done_date', array('Multi_echo_T2_Scan_done{@}=={@}Complete|Partial', 'Multi_echo_T2_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'Multi_echo_T2_Scan_done_date_group');
        $this->XINRegisterRule('Multi_echo_T2_Scan_done_date_status', array('Multi_echo_T2_Scan_done{@}=={@}Complete|Partial', 'Multi_echo_T2_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'Multi_echo_T2_Scan_done_date_group');
        $this->form->addElement('select', "Multi_echo_T2_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('Multi_echo_T2_Comments', 'Comments', array('Multi_echo_T2_Comments{@}=={@}NEVER_REQUIRED'));

        $this->form->addElement('header', null, 'High res. T2');
        $this->form->addElement('static', null, 'SIEMENS: tse-vfl');
        $this->form->addElement('select', 'High_res_T2_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('High_res_T2_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('High_res_T2_Scan_done_date', array('High_res_T2_Scan_done{@}=={@}Complete|Partial', 'High_res_T2_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'High_res_T2_Scan_done_date_group');
        $this->XINRegisterRule('High_res_T2_Scan_done_date_status', array('High_res_T2_Scan_done{@}=={@}Complete|Partial', 'High_res_T2_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'High_res_T2_Scan_done_date_group');
        $this->form->addElement('select', "High_res_T2_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('High_res_T2_Comments', 'Comments', array('High_res_T2_Comments{@}=={@}NEVER_REQUIRED'));

        $this->rules();

    }

    //DTI
    function _page7(){

        $this->form->addElement('header', null, 'Fieldmap for DTI');
        $this->form->addElement('static', null, 'SIEMENS: ep2d_diff');
        $this->form->addElement('select', 'Fieldmap_DTI_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('Fieldmap_DTI_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('Fieldmap_DTI_Scan_done_date', array('Fieldmap_DTI_Scan_done{@}=={@}Complete|Partial', 'Fieldmap_DTI_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'Fieldmap_DTI_Scan_done_date_group');
        $this->XINRegisterRule('Fieldmap_DTI_Scan_done_date_status', array('Fieldmap_DTI_Scan_done{@}=={@}Complete|Partial', 'Fieldmap_DTI_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'Fieldmap_DTI_Scan_done_date_group');
        $this->form->addElement('select', "Fieldmap_DTI_1_number_attempts", "Number of attempts for scan 1:", $this->oneToTen);
        $this->form->addElement('select', "Fieldmap_DTI_2_number_attempts", "Number of attempts for scan 2:", $this->oneToTen);
        $this->form->addElement('select', "Fieldmap_DTI_number_complete_scans", "Number of complete scans:", array(""=>NULL, "1"=>"1", "2"=>"2", "3"=>"3","4"=>"4","5"=>"5","6"=>"6", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule('Fieldmap_DTI_number_complete_scans', array('Fieldmap_DTI_Scan_done{@}=={@}Complete'), 'Required if this sequence was acquired');
        $this->form->addElement('select', "Fieldmap_DTI_1_order", "Was scan 1 acquired before or after DTI?", array(""=>NULL, "before"=>"Before", "after"=>"After", "not_answered"=>"Not Answered"));
        $this->form->addElement('select', "Fieldmap_DTI_2_order", "Was scan 2 acquired before or after DTI?", array(""=>NULL, "before"=>"Before", "after"=>"After", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule('Fieldmap_DTI_1_order', array('Fieldmap_DTI_number_complete_scans{@}=={@}1|2'), 'Required if at least 1 complete scan');
        $this->XINRegisterRule('Fieldmap_DTI_2_order', array('Fieldmap_DTI_number_complete_scans{@}=={@}2'), 'Required if more than 1 complete scan');
        $this->addTextAreaElement('Fieldmap_DTI_Comments', 'Comments', array('Fieldmap_DTI_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('header', null, '64 Direction DTI');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff');
        $this->form->addElement('select', 'DTI64_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('DTI64_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('DTI64_Scan_done_date', array('DTI64_Scan_done{@}=={@}Complete|Partial', 'DTI64_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'DTI64_Scan_done_date_group');
        $this->XINRegisterRule('DTI64_Scan_done_date_status', array('DTI64_Scan_done{@}=={@}Complete|Partial', 'DTI64_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'DTI64_Scan_done_date_group');
        $this->form->addElement('select', "DTI64_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('DTI64_Comments', 'Comments', array('DTI64_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('header', null, '20 Direction DTI b0');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff');
        $this->form->addElement('select', 'DTI20_b0_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('DTI20_b0_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('DTI20_b0_Scan_done_date', array('DTI20_b0_Scan_done{@}=={@}Complete|Partial', 'DTI20_b0_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'DTI20_b0_Scan_done_date_group');
        $this->XINRegisterRule('DTI20_b0_Scan_done_date_status', array('DTI20_b0_Scan_done{@}=={@}Complete|Partial', 'DTI20_b0_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'DTI20_b0_Scan_done_date_group');
        $this->form->addElement('select', "DTI20_b0_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('DTI20_b0_Comments', 'Comments', array('DTI20_b0_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('header', null, '20 Direction DTI b2000');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff');
        $this->form->addElement('select', 'DTI20_b2000_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('DTI20_b2000_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('DTI20_b2000_Scan_done_date', array('DTI20_b2000_Scan_done{@}=={@}Complete|Partial', 'DTI20_b2000_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'DTI20_b2000_Scan_done_date_group');
        $this->XINRegisterRule('DTI20_b2000_Scan_done_date_status', array('DTI20_b2000_Scan_done{@}=={@}Complete|Partial', 'DTI20_b2000_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'DTI20_b2000_Scan_done_date_group');
        $this->form->addElement('select', "DTI20_b2000_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('DTI20_b2000_Comments', 'Comments', array('DTI20_b2000_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('header', null, '20 Direction DTI b3000');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff');
        $this->form->addElement('select', 'DTI20_b3000_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('DTI20_b3000_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('DTI20_b3000_Scan_done_date', array('DTI20_b3000_Scan_done{@}=={@}Complete|Partial', 'DTI20_b3000_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'DTI20_b3000_Scan_done_date_group');
        $this->XINRegisterRule('DTI20_b3000_Scan_done_date_status', array('DTI20_b3000_Scan_done{@}=={@}Complete|Partial', 'DTI20_b3000_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'DTI20_b3000_Scan_done_date_group');
        $this->form->addElement('select', "DTI20_b3000_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('DTI20_b3000_Comments', 'Comments', array('DTI20_b3000_Comments{@}=={@}NEVER_REQUIRED'));

        $this->form->addElement('header', null, 'msDWI b0 AP');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff_SliceAcc_v3');
        $this->form->addElement('select', 'msDWI_b0_AP_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('msDWI_b0_AP_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('msDWI_b0_AP_Scan_done_date', array('msDWI_b0_AP_Scan_done{@}=={@}Complete|Partial', 'msDWI_b0_AP_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b0_AP_Scan_done_date_group');
        $this->XINRegisterRule('msDWI_b0_AP_Scan_done_date_status', array('msDWI_b0_AP_Scan_done{@}=={@}Complete|Partial', 'msDWI_b0_AP_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b0_AP_Scan_done_date_group');
        $this->form->addElement('select', "msDWI_b0_AP_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('msDWI_b0_AP_Comments', 'Comments', array('msDWI_b0_AP_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'msDWI_b0_AP_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'msDWI_b0_AP_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');

        $this->form->addElement('header', null, 'msDWI b0 PA');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff_SliceAcc_v3');
        $this->form->addElement('select', 'msDWI_b0_PA_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('msDWI_b0_PA_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('msDWI_b0_PA_Scan_done_date', array('msDWI_b0_PA_Scan_done{@}=={@}Complete|Partial', 'msDWI_b0_PA_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b0_PA_Scan_done_date_group');
        $this->XINRegisterRule('msDWI_b0_PA_Scan_done_date_status', array('msDWI_b0_PA_Scan_done{@}=={@}Complete|Partial', 'msDWI_b0_PA_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b0_PA_Scan_done_date_group');
        $this->form->addElement('select', "msDWI_b0_PA_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('msDWI_b0_PA_Comments', 'Comments', array('msDWI_b0_PA_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'msDWI_b0_PA_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'msDWI_b0_PA_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');

        $this->form->addElement('header', null, 'msDWI b1000 AP');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff_SliceAcc_v3');
        $this->form->addElement('select', 'msDWI_b1000_AP_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('msDWI_b1000_AP_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('msDWI_b1000_AP_Scan_done_date', array('msDWI_b1000_AP_Scan_done{@}=={@}Complete|Partial', 'msDWI_b1000_AP_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b1000_AP_Scan_done_date_group');
        $this->XINRegisterRule('msDWI_b1000_AP_Scan_done_date_status', array('msDWI_b1000_AP_Scan_done{@}=={@}Complete|Partial', 'msDWI_b1000_AP_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b1000_AP_Scan_done_date_group');
        $this->form->addElement('select', "msDWI_b1000_AP_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('msDWI_b1000_AP_Comments', 'Comments', array('msDWI_b1000_AP_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'msDWI_b1000_AP_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'msDWI_b1000_AP_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');

        $this->form->addElement('header', null, 'msDWI b1000 PA');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff_SliceAcc_v3');
        $this->form->addElement('select', 'msDWI_b1000_PA_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('msDWI_b1000_PA_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('msDWI_b1000_PA_Scan_done_date', array('msDWI_b1000_PA_Scan_done{@}=={@}Complete|Partial', 'msDWI_b1000_PA_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b1000_PA_Scan_done_date_group');
        $this->XINRegisterRule('msDWI_b1000_PA_Scan_done_date_status', array('msDWI_b1000_PA_Scan_done{@}=={@}Complete|Partial', 'msDWI_b1000_PA_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b1000_PA_Scan_done_date_group');
        $this->form->addElement('select', "msDWI_b1000_PA_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('msDWI_b1000_PA_Comments', 'Comments', array('msDWI_b1000_PA_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'msDWI_b1000_PA_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'msDWI_b1000_PA_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');

        $this->form->addElement('header', null, 'msDWIb2000 AP');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff_SliceAcc_v3');
        $this->form->addElement('select', 'msDWI_b2000_AP_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('msDWI_b2000_AP_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('msDWI_b2000_AP_Scan_done_date', array('msDWI_b2000_AP_Scan_done{@}=={@}Complete|Partial', 'msDWI_b2000_AP_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b2000_AP_Scan_done_date_group');
        $this->XINRegisterRule('msDWI_b2000_AP_Scan_done_date_status', array('msDWI_b2000_AP_Scan_done{@}=={@}Complete|Partial', 'msDWI_b2000_AP_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b2000_AP_Scan_done_date_group');
        $this->form->addElement('select', "msDWI_b2000_AP_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('msDWI_b2000_AP_Comments', 'Comments', array('msDWI_b2000_AP_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'msDWI_b2000_AP_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'msDWI_b2000_AP_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');

        $this->form->addElement('header', null, 'msDWIb2000 PA');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff_SliceAcc_v3');
        $this->form->addElement('select', 'msDWI_b2000_PA_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('msDWI_b2000_PA_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('msDWI_b2000_PA_Scan_done_date', array('msDWI_b2000_PA_Scan_done{@}=={@}Complete|Partial', 'msDWI_b2000_PA_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b2000_PA_Scan_done_date_group');
        $this->XINRegisterRule('msDWI_b2000_PA_Scan_done_date_status', array('msDWI_b2000_PA_Scan_done{@}=={@}Complete|Partial', 'msDWI_b2000_PA_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'msDWI_b2000_PA_Scan_done_date_group');
        $this->form->addElement('select', "msDWI_b2000_PA_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('msDWI_b2000_PA_Comments', 'Comments', array('msDWI_b2000_PA_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'msDWI_b2000_PA_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'msDWI_b2000_PA_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');

        $this->rules();

    }

    //Calibrated
    function _page8(){

        $asleep = array(null=>"","not_at_all"=>"Not at all","dozed_off"=>"Dozed off","yes"=>"Yes","not_answered"=>"Not Answered");
        $this->form->addElement('header', null, 'Calibrated fMRI');
        $this->form->addElement('static', null, 'USER: ep2d_DE_pcasl_phcorr_mosaic');
        $this->form->addElement('select', 'Calibrated_fMRI_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('Calibrated_fMRI_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('Calibrated_fMRI_Scan_done_date', array('Calibrated_fMRI_Scan_done{@}=={@}Complete|Partial', 'Calibrated_fMRI_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'Calibrated_fMRI_Scan_done_date_group');
        $this->XINRegisterRule('Calibrated_fMRI_Scan_done_status', array('Calibrated_fMRI_Scan_done{@}=={@}Complete|Partial', 'Calibrated_fMRI_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'Calibrated_fMRI_Scan_done_date_group');
        $this->form->addElement('select', "Calibrated_fMRI_number_attempts", "Number of scan attempts", $this->oneToTen);
        $this->addTextAreaElement('Calibrated_fMRI_Comments', 'Comments', array('Calibrated_fMRI_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('select', "Calibrated_fMRI_asleep", "Was participant asleep during acquisition?", $asleep);
        $this->addTextAreaElement('Calibrated_fMRI_sample_line', 'Sample line', array('Calibrated_fMRI_sample_line{@}=={@}NEVER_REQUIRED'));
        $this->addTextAreaElement('Calibrated_fMRI_mask', 'Mask', array('Calibrated_fMRI_mask{@}=={@}NEVER_REQUIRED'));
        $this->addTextAreaElement('Calibrated_fMRI_medical_air', 'Medical air', array('Calibrated_fMRI_medical_air{@}=={@}NEVER_REQUIRED'));
        $this->addTextAreaElement('Calibrated_fMRI_50_O2', '50% O2', array('Calibrated_fMRI_50_O2{@}=={@}NEVER_REQUIRED'));
        $this->addTextAreaElement('Calibrated_fMRI_5_CO2', '5% CO2', array('Calibrated_fMRI_5_C02{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'Calibrated_fMRI_physiological_data1', 'Upload the physiological data file 1 (.acq file) (optional)');
        $this->form->addElement('static', 'Calibrated_fMRI_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'Calibrated_fMRI_physiological_data2', 'Upload the physiological data file 2 (.txt file) (optional)');
        $this->form->addElement('static', 'Calibrated_fMRI_physiological_data2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement('header', null, 'Fieldmap for Calibrated fMRI');
        $this->form->addElement('static', null, 'SIEMENS: gre_field_mapping');
        $this->form->addElement('select', 'Fieldmap_Calibrated_fMRI_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('Fieldmap_Calibrated_fMRI_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('Fieldmap_Calibrated_fMRI_Scan_done_date', array('Fieldmap_Calibrated_fMRI_Scan_done{@}=={@}Complete|Partial', 'Fieldmap_Calibrated_fMRI_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'Fieldmap_Calibrated_fMRI_Scan_done_date_group');
        $this->XINRegisterRule('Fieldmap_Calibrated_fMRI_Scan_done_date_status', array('Fieldmap_Calibrated_fMRI_Scan_done{@}=={@}Complete|Partial', 'Fieldmap_Calibrated_fMRI_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'Fieldmap_Calibrated_fMRI_Scan_done_date_group');
        $this->form->addElement('select', "Fieldmap_Calibrated_fMRI_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('Fieldmap_Calibrated_fMRI_Comments', 'Comments', array('Fieldmap_Calibrated_fMRI_Comments{@}=={@}NEVER_REQUIRED'));

        $this->rules();

    }

    //MP2RAGE
    function _page9(){

        $this->form->addElement('header', null, 'MP2RAGE');
        $this->form->addElement('static', null, 'USER: tfl_wip900b17a');
        $this->form->addElement('select', 'MP2RAGE_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('MP2RAGE_Scan_done', 'If so, when?', $this->dateOptions);
        $this->XINRegisterRule('MP2RAGE_Scan_done_date', array('MP2RAGE_Scan_done{@}=={@}Complete|Partial', 'MP2RAGE_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'MP2RAGE_Scan_done_date_group');
        $this->XINRegisterRule('MP2RAGE_Scan_done_date_status', array('MP2RAGE_Scan_done{@}=={@}Complete|Partial', 'MP2RAGE_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'MP2RAGE_Scan_done_date_group');
        $this->form->addElement("select", "MP2RAGE_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('MP2RAGE_Comments', 'Comments', array('MP2RAGE_Comments{@}=={@}NEVER_REQUIRED'));

        $this->rules();

    }

    // methods available to all children
    /**
     * preprocesses the array of values to be saved into the database
     * (such as to rearrange date fields)
     *
     * @param array $values      the array of values ready to be passed to
     * an Database::update call as the set array
     * @return void
     * @access private
     */

    function _saveValues($values)
    {
        $timepoint =& TimePoint::singleton($this->getSessionID());
        $candidate =& Candidate::singleton($timepoint->getCandID());
        $this->_nullStatus($values);

        if(isset($values['Date_taken'])) {
            $this->_saveCandidateAge($values);
        }

        $uploadFiles = array('1'=>'BOLD_Encoding_Enrollment_physiological_data1', '2'=>'BOLD_Encoding_Enrollment_physiological_data2', '3'=>'BOLD_Encoding_Enrollment_task1', '4'=>"BOLD_Encoding_Enrollment_task2", '5'=>'BOLD_Retrieval_Enrollment_physiological_data1', '6'=>'BOLD_Retrieval_Enrollment_physiological_data2', '7'=>'BOLD_Retrieval_Enrollment_task1', '8'=>"BOLD_Retrieval_Enrollment_task2", '9'=>'BOLD_Resting_physiological_data1', '10'=>'BOLD_Resting_physiological_data2', '11'=>'BOLD_Resting_physiological_data3', '12'=>"BOLD_Resting_physiological_data4", '13'=>'BOLD_Encoding_physiological_data1', '14'=>'BOLD_Encoding_physiological_data2', '15'=>'BOLD_Encoding_task1', '16'=>"BOLD_Encoding_task2", '17'=>'BOLD_Retrieval_physiological_data1', '18'=>'BOLD_Retrieval_physiological_data2', '19'=>'BOLD_Retrieval_task1', '20'=>"BOLD_Retrieval_task2", '21'=>'ASL_physiological_data1', '22'=>'Calibrated_fMRI_physiological_data1', '23'=>'Calibrated_fMRI_physiological_data2', '24'=>'msDWI_b0_AP_physiological_data1', '25'=>'msDWI_b0_PA_physiological_data1', '26'=>'msDWI_b1000_AP_physiological_data1', '27'=>'msDWI_b1000_PA_physiological_data1', '28'=>'msDWI_b2000_AP_physiological_data1', '29'=>'msDWI_b2000_PA_physiological_data1');
        foreach ($uploadFiles as $f=>$v) {
            if(isset($values["{$v}"]) && !empty($values["{$v}"]['name'])) {

                require_once "File_Upload.class.inc";
                $file=new File_Upload;

                //pass the existing form ($form) by reference to File_Upload, and register the file_upload field names being used.
                $file->registerForm($this->form);

                //Tell File_Upload what file handlers to use.
                $file->setFileHandler($v, $this);

                $file->setFieldName($v);

                //Set the target directory that you want files moved into once they are validated and processed.
                $config = NDB_Config::singleton();
                $dir = $config->getSetting("UploadDir");
                if(empty($dir)) {
                    $dir = ".";
                }

                $file->setBaseUploadDirectory($dir . "/mri_parameter_directions");

                //Set the prefix to prepend to the filenames
                //$file->setFilenamePrefix($timepoint->getVisitLabel()."-".$this->testName."-");

                //set the the IDs to the handler functions.
                $file->setHandlerArgs(array("CommentID"=>$this->getCommentID(),
                            "candID"=>$candidate->getCandID(),
                            "PSCID"=>$candidate->getPSCID(),
                            "visitLabel"=>$timepoint->getVisitLabel(),
                            "username"=>$_SESSION['State']->getUsername(),
                            "values"=>$values)
                        );

                //If the form is validated, call File_Upload::processFiles() which loops through the files and 
                //proccesses them (including verify, move, and import steps)

                $file->processFiles();
            }


            //echo error messages
            if(!empty($file->errorLog)){
                while(list($fileType,$fileErrors)=each($file->errorLog)){
                    foreach($fileErrors AS $error){
                        echo "<span style='color:red'><b>Upload Error</b> $fileType: $error</span><br>";
                    }
                }
            } 

            //Make copy of values array so you can modify/unset all file upload fields
            $values2 = $values;
            unset($values2['candID'], $values2['sessionID'], $values2['commentID'], $values2['test_name'], $values2['page'], $values2['fire_away'], $values2['subtest'], $values2['MAX_FILE_SIZE']); //, $values["{$v}"]); 
            foreach ($uploadFiles as $a=>$b) {
                unset($values2[$b]);
            }

            $this->_save($values2);
        } 
    }

    /**
     * isValid checks the validity of the file.
     *
     * @param     string  $file    The full filename including directory.
     *
     * @return    bool    $success		if operation succeeded
     * @access    public
     */
    function isValid(&$file, $args){
        $fp=fopen($file->fileInfo['tmp_name'], "r");
        $contents=fread($fp,filesize($file->fileInfo['tmp_name']));
        $fieldname = $file->getFieldName();
        if(preg_match("/directions/", $fieldname))
            $fileType = "directions";
        fclose($fp);

        if ($fileType == "directions") {
            $lines=explode("\n",$contents);

            $i = 0;
            $size = count($lines);
            while(!preg_match("/\[directions\s*\=\s*65\]/", $lines[$i++])){
                if($i > $size){
                    echo("<font color='red'>Improper format: Can't find entry with 65 directions.</font><BR>");
                    return false;
                }
            }
            if(!preg_match("/CoordinateSystem\s*=\s*.+/", $lines[$i++])){
                echo("<font color='red'>Improper format: Can't find coordinate system.</font><BR>");
                return false;
            }
            if(!preg_match("/Normalisation\s*=\s*.+/", $lines[$i++])){
                echo("<font color='red'>Improper format: Can't find normalization.</font><BR>");
                return false;
            }

        }
        return true;

    }

    /**
     * importFile imports the vineland file into the database.
     *
     * @param     object       $file    A reference to the file object (passed automatically by callFileHandler)
     * @param     assoc_array  $args    The arguments passed to the function they must be:
     *   -
     *
     * @return    bool    $success		if operation succeeded
     * @access    public
     */
    function importFile(&$file, $args){
        $fp=fopen($file->fileInfo['tmp_name'], "r");
        $contents=fread($fp,filesize($file->fileInfo['tmp_name']));
        $fieldname = $file->getFieldName();
        if(preg_match("/physiological/", $fieldname))
            $fileType = "physiological";
        elseif(preg_match("/task/", $fieldname))
            $fileType = "task";
        else
            $fileType = "directions";
        fclose($fp);

        $values=array(
                'UserID'    =>$args['username'],
                "{$fieldname}_file_name" => $file->getDestinationFilename(),
                "{$fieldname}_file_type" => $fileType,
                "{$fieldname}_data_dir" => $file->getDestinationDirectory()
                );

        if ($fileType == "directions") {
            //Cycle through the lines and extract the data
            $lines=explode("\n",$contents);

            $i = 0;
            $size = count($lines);

            while(!preg_match("/\[directions\s*\=\s*65\]/", $lines[$i++]) && $i < $size);
            $result = preg_split("/\s*\=\s*/", $lines[$i++]);
            $values["coordinate_system"] = trim($result[1]);
            $result = preg_split("/\s*\=\s*/", $lines[$i++]);
            $values["normalization"] = trim($result[1]);

        }

        $db =& Database::singleton();

        $result = $db->update($this->testName, $values, array('CommentID'=>$args['CommentID']));

        return true;
    }

    function formatDate($date){
        if(empty($date)){
            return null;
        }
        $dateBits = explode('/', $date);
        return sprintf("%04d-%02d-%02d", $dateBits[2], $dateBits[0], $dateBits[1]); 
    }

    /**
     * getTargetDirectory retrieves info about where the file should be stored.
     *
     * The returned directory is ADDED to the baseUploadDirectory proprety.  It should have a trailing slash.
     *
     * @param     string  $file    The full filename including directory.
     *
     * @return    bool    $success		if operation succeeded
     * @access    public
     */
    function getTargetDirectory(&$file, $args){
        $db =& Database::singleton();
        $visitLabel = $db->pselectOne("SELECT Visit_label from session where ID = '" . $_REQUEST['sessionID'] . "'", array());
        $output=$args['candID'] . "_" . $visitLabel . "/";
        return $output;
    }
}
?>
