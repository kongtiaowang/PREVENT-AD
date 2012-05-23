<?php
require_once('RequiredIf.inc');

class NDB_BVL_Instrument_mri_parameter_form extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $yes_no = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
    var $yes_no_partial = array(""=>NULL, "No"=>"No", "Complete"=>"Yes, Complete Acquisition", "Partial"=>"Yes, Partial Acquisition", "not_answered"=>"Not Answered");
    var $oneToTen = array();
    var $uploadFiles = array('BOLD_Encoding_Enrollment_physiological_data1', 'BOLD_Encoding_Enrollment_physiological_data2', 'BOLD_Encoding_Enrollment_task', 'BOLD_Retrieval_Enrollment_physiological_data1', 'BOLD_Retrieval_Enrollment_physiological_data2', 'BOLD_Retrieval_Enrollment_task', 'BOLD_Resting_physiological_data1', 'BOLD_Resting_physiological_data2', 'BOLD_Encoding_physiological_data1', 'BOLD_Encoding_physiological_data2', 'BOLD_Encoding_task', 'BOLD_Retrieval_physiological_data1', 'BOLD_Retrieval_physiological_data2', 'BOLD_Retrieval_task', 'directions_file');

    /**
    * sets up basic data, such as the HTML_Quickform object, and so on.
    *
    * @param string $commentID  the CommentID identifying the data to load
    * @param string $page       if a multipage form, the page to show
    * @return void
    * @access public
    */
    function setup($commentID, $page){

        $this->formType="XIN";
        $this->form = new HTML_Quickform('test_form');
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
        $this->dateTimeFields=array("Date_taken", "wait_time", "total_duration", "T1_Scan_done", "FLAIR_Scan_done", "Fieldmap_Scan_done", "DTI64_Scan_done", "BOLD_Retrieval_Enrollment_Scan_done", "BOLD_Resting_Scan_done", "BOLD_Encoding_Scan_done", "High_res_T1W_TI_Scan_done", "High_res_T1W_Scan_done", "BOLD_Retrieval_Scan_done");

        $this->_requiredElements = array('Date_taken', 'Examiner', 'session_attempts');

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
        if(PEAR::isError($db)) {
            return PEAR::raiseError ("Could not connect to database: ".$db->getMessage());
        }
        
        $query = "SELECT * FROM ".$this->table." WHERE CommentID='".$this->getCommentID()."'";
        $db->selectRow($query, $record);
        
        if (PEAR::isError($record)) {
           $record = array();
        }
        
        for($i=0; $i < 65; $i++){
            $vector_x = number_format($record["vector{$i}_x"], 5);
            $vector_y = number_format($record["vector{$i}_y"], 5);
            $vector_z = number_format($record["vector{$i}_z"], 5);

            $this->localDefaults["vector{$i}"] = "({$vector_x}, {$vector_y}, {$vector_z})";
        }
        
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
        if(ereg("mri_parameter_form(_page[0-9]+)",$this->page,$matches)){
            call_user_method($matches[1], &$this);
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
    }

    function _page1(){
        $this->form->addElement('header', 'instrument_title', "MRI Parameter Form");
        $this->form->addElement("static", null, "</br>");
        $range = array_combine(range(1, 10), range(1, 10));
        $this->oneToTen = array(null=>"") + ($range) + array("not_answered" => "Not Answered");

        $this->addTextElement("technologist", "Technologist:");
        $this->form->addElement("select", "session_attempts", "Number of Session Attempts:", $this->oneToTen);
        $this->addHourMinElement("wait_time", "Wait Time for Scanner (minutes)");
        $this->addHourMinElement("total_duration", "Total Duration of Session (minutes)");
        $this->form->addElement('select','sedation', "Is the candidate on any medication?", $this->yes_no);
        $this->addTextAreaElement("medication_specify", $this->indent . "If yes, specify:"); 
        $this->XINRegisterRule("medication_specify", array("sedation{@}=={@}yes"), 'Required if on medication');


        $this->form->addElement('header', null, 'Localizer + T2 Sag');
        $this->form->addElement('static', null, 'Scan time: 1-2 min (exact details are not critical)');
        $this->form->addElement('header', null, 'T1W ADNI');
        $this->form->addElement('static', null, 'SIEMENS: tfl');
        $this->form->addElement('select', 'T1_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('T1_Scan_done', 'If so, when?'); 
        $this->XINRegisterRule('T1_Scan_done_date', array('T1_Scan_done{@}=={@}Complete|Partial', 'T1_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'T1_Scan_done_date_group');
        $this->XINRegisterRule('T1_Scan_done_date_status', array('T1_Scan_done{@}=={@}Complete|Partial', 'T1_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'T1_Scan_done_date_group');
        $this->form->addElement("select", "T1_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('T1_Comments', 'Comments', array('T1_Comments{@}=={@}NEVER_REQUIRED'));


        $this->form->addElement('header', null, 'FLAIR');
        $this->form->addElement('static', null, 'SIEMENS: tse');
        $this->form->addElement('select', 'FLAIR_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('FLAIR_Scan_done', 'If so, when?');
        $this->XINRegisterRule('FLAIR_Scan_done_date', array('FLAIR_Scan_done{@}=={@}Complete|Partial', 'FLAIR_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'FLAIR_Scan_done_date_group');
        $this->XINRegisterRule('FLAIR_Scan_done_date_status', array('FLAIR_Scan_done{@}=={@}Complete|Partial', 'FLAIR_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'FLAIR_Scan_done_date_group');
        $this->form->addElement('select', "FLAIR_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('FLAIR_Comments', 'Comments', array('FLAIR_Comments{@}=={@}NEVER_REQUIRED'));


        $this->form->addElement('header', null, 'Fieldmap');
        $this->form->addElement('static', null, 'SIEMENS: ep2d_diff');
        $this->form->addElement('select', 'Fieldmap_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('Fieldmap_Scan_done', 'If so, when?');
        $this->XINRegisterRule('Fieldmap_Scan_done_date', array('Fieldmap_Scan_done{@}=={@}Complete|Partial', 'Fieldmap_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'Fieldmap_Scan_done_date_group');
        $this->XINRegisterRule('Fieldmap_Scan_done_date_status', array('Fieldmap_Scan_done{@}=={@}Complete|Partial', 'Fieldmap_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'Fieldmap_Scan_done_date_group');
        $this->form->addElement('select', "Fieldmap_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->form->addElement('select', "Fieldmap_number_complete_scans", "Number of complete scans:", array(""=>NULL, "1"=>"1", "2"=>"2", "not_answered"=>"Not Answered"));
        $this->form->addElement('select', "Fieldmap_1_order", "Was scan 1 acquired before or after DTI?", array(""=>NULL, "before"=>"Before", "after"=>"After", "not_answered"=>"Not Answered"));
        $this->form->addElement('select', "Fieldmap_2_order", "Was scan 2 acquired before or after DTI?", array(""=>NULL, "before"=>"Before", "after"=>"After", "not_answered"=>"Not Answered"));
        $this->XINRegisterRule('Fieldmap_1_order', array('Fieldmap_number_complete_scans{@}=={@}1|2'), 'Required if at least 1 complete scan'); 
        $this->XINRegisterRule('Fieldmap_2_order', array('Fieldmap_number_complete_scans{@}=={@}2'), 'Required if more than 1 complete scan');
        $this->addTextAreaElement('Fieldmap_Comments', 'Comments', array('T1_Comments{@}=={@}NEVER_REQUIRED'));


        $this->form->addElement('header', null, '64 Direction DTI');
        $this->form->addElement('static', null, 'SIEMENS: epd2_diff');
        $this->form->addElement('select', 'DTI64_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('DTI64_Scan_done', 'If so, when?');
        $this->XINRegisterRule('DTI64_Scan_done_date', array('DTI64_Scan_done{@}=={@}Complete|Partial', 'DTI64_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'DTI64_Scan_done_date_group');
        $this->XINRegisterRule('DTI64_Scan_done_date_status', array('DTI64_Scan_done{@}=={@}Complete|Partial', 'DTI64_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'DTI64_Scan_done_date_group');
        $this->form->addElement('select', "DTI64_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('DTI64_Comments', 'Comments', array('DTI64_Comments{@}=={@}NEVER_REQUIRED'));


        $this->form->addElement('header', null, 'Encoding BOLD (Enrollment)');
        $this->form->addElement('static', null, 'SIEMENS: epd2_pace');
        $this->form->addElement('select', 'BOLD_Encoding_Enrollment_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('BOLD_Encoding_Enrollment_Scan_done', 'If so, when?');
        $this->XINRegisterRule('BOLD_Encoding_Enrollment_Scan_done_date', array('BOLD_Encoding_Enrollment_Scan_done{@}=={@}Complete|Partial', 'BOLD_Encoding_Enrollment_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Encoding_Enrollment_Scan_done_date_group');
        $this->XINRegisterRule('BOLD_Encoding_Enrollment_Scan_done_date_status', array('BOLD_Encoding_Enrollment_Scan_done{@}=={@}Complete|Partial', 'BOLD_Encoding_Enrollment_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Encoding_Enrollment_Scan_done_date_group');
        $this->form->addElement('select', "BOLD_Encoding_Enrollment_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('BOLD_Encoding_Enrollment_Comments', 'Comments', array('BOLD_Encoding_Enrollment_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'BOLD_Encoding_Enrollment_physiological_data1', 'Upload the physiological data file 1 (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_Enrollment_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Encoding_Enrollment_physiological_data2', 'Upload the physiological data file 2 (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_Enrollment_physiological_data2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Encoding_Enrollment_task', 'Upload the task file (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_Enrollment_task_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');


        $this->form->addElement('header', null, 'Retrieval BOLD (Enrollment)');
        $this->form->addElement('static', null, 'SIEMENS: epd2_pace');
        $this->form->addElement('select', 'BOLD_Retrieval_Enrollment_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('BOLD_Retrieval_Enrollment_Scan_done', 'If so, when?');
        $this->XINRegisterRule('BOLD_Retrieval_Enrollment_Scan_done_date', array('BOLD_Retrieval_Enrollment_Scan_done{@}=={@}Complete|Partial', 'BOLD_Retrieval_Enrollment_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Retrieval_Enrollment_Scan_done_date_group');
        $this->XINRegisterRule('BOLD_Retrieval_Enrollment_Scan_done_date_status', array('BOLD_Retrieval_Enrollment_Scan_done{@}=={@}Complete|Partial', 'BOLD_Retrieval_Enrollment_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Retrieval_Enrollment_Scan_done_date_group');
        $this->form->addElement('select', "BOLD_Retrieval_Enrollment_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('BOLD_Retrieval_Enrollment_Comments', 'Comments', array('BOLD_Retrieval_Enrollment_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'BOLD_Retrieval_Enrollment_physiological_data1', 'Upload the physiological data file 1 (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_Enrollment_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Retrieval_Enrollment_physiological_data2', 'Upload the physiological data file 2 (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_Enrollment_physiological_data2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Retrieval_Enrollment_task', 'Upload the task file (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_Enrollment_task_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');


        $this->form->addElement('header', null, 'Resting BOLD');
        $this->form->addElement('static', null, 'SIEMENS: epd2_pace');
        $this->form->addElement('select', 'BOLD_Resting_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('BOLD_Resting_Scan_done', 'If so, when?');
        $this->XINRegisterRule('BOLD_Resting_Scan_done_date', array('BOLD_Resting_Scan_done{@}=={@}Complete|Partial', 'BOLD_Resting_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Resting_Scan_done_date_group');
        $this->XINRegisterRule('BOLD_Resting_Scan_done_date_status', array('BOLD_Resting_Scan_done{@}=={@}Complete|Partial', 'BOLD_Resting_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Resting_Scan_done_date_group');
        $this->form->addElement('select', "BOLD_Resting_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->form->addElement('select', 'BOLD_Resting_number_complete_scans', 'Number of complete scans:', array(""=>NULL, "1"=>"1", "2"=>"2", "not_answered"=>"Not Answered")); 
        $this->addTextAreaElement('BOLD_Resting_Comments', 'Comments', array('BOLD_Resting_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'BOLD_Resting_physiological_data1', 'Upload the physiological data file 1 (optional)');
        $this->form->addElement('static', 'BOLD_Resting_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Resting_physiological_data2', 'Upload the physiological data file 2 (optional)');
        $this->form->addElement('static', 'BOLD_Resting_physiological_data2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement("static", null, "</br>");


        $this->form->addElement('header', null, 'Encoding BOLD (Not Enrollment)');
        $this->form->addElement('static', null, 'SIEMENS: epd2_pace');
        $this->form->addElement('select', 'BOLD_Encoding_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('BOLD_Encoding_Scan_done', 'If so, when?');
        $this->XINRegisterRule('BOLD_Encoding_Scan_done_date', array('BOLD_Encoding_Scan_done{@}=={@}Complete|Partial', 'BOLD_Encoding_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Encoding_Scan_done_date_group');
        $this->XINRegisterRule('BOLD_Encoding_Scan_done_date_status', array('BOLD_Encoding_Scan_done{@}=={@}Complete|Partial', 'BOLD_Encoding_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Encoding_Scan_done_date_group');
        $this->form->addElement('select', "BOLD_Encoding_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('BOLD_Encoding_Comments', 'Comments', array('BOLD_Encoding_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'BOLD_Encoding_physiological_data1', 'Upload the physiological data file 1 (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Encoding_physiological_data2', 'Upload the physiological data file 2 (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_physiological_data2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Encoding_task', 'Upload the task file (optional)');
        $this->form->addElement('static', 'BOLD_Encoding_task_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');


        $this->form->addElement('header', null, 'High res. T1W (TI 900)');
        $this->form->addElement('static', null, 'SIEMENS: tfl');
        $this->form->addElement('select', 'High_res_T1W_TI_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('High_res_T1W_TI_Scan_done', 'If so, when?');
        $this->XINRegisterRule('High_res_T1W_TI_Scan_done_date', array('High_res_T1W_TI_Scan_done{@}=={@}Complete|Partial', 'High_res_T1W_TI_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'High_res_T1W_TI_Scan_done_date_group');
        $this->XINRegisterRule('High_res_T1W_TI_Scan_done_date_status', array('High_res_T1W_TI_Scan_done{@}=={@}Complete|Partial', 'High_res_T1W_TI_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'High_res_T1W_TI_Scan_done_date_group');
        $this->form->addElement('select', "High_res_T1W_TI_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('High_res_T1W_TI_Comments', 'Comments', array('High_res_T1W_TI_Comments{@}=={@}NEVER_REQUIRED'));


        $this->form->addElement('header', null, 'High res. T1W (no TI)');
        $this->form->addElement('static', null, 'SIEMENS: tfl');
        $this->form->addElement('select', 'High_res_T1W_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('High_res_T1W_Scan_done', 'If so, when?');
        $this->XINRegisterRule('High_res_T1W_Scan_done_date', array('High_res_T1W_Scan_done{@}=={@}Complete|Partial', 'High_res_T1W_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'High_res_T1W_Scan_done_date_group');
        $this->XINRegisterRule('High_res_T1W_Scan_done_date_status', array('High_res_T1W_Scan_done{@}=={@}Complete|Partial', 'High_res_T1W_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'High_res_T1W_Scan_done_date_group');
        $this->form->addElement('select', "High_res_T1W_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('High_res_T1W_Comments', 'Comments', array('High_res_T1W_Comments{@}=={@}NEVER_REQUIRED'));


        $this->form->addElement('header', null, 'Retrieval BOLD (Not Enrollment)');
        $this->form->addElement('static', null, 'SIEMENS: epd2_pace');
        $this->form->addElement('select', 'BOLD_Retrieval_Scan_done', 'Was this sequence acquired?', $this->yes_no_partial);
        $this->addDateElement('BOLD_Retrieval_Scan_done', 'If so, when?');
        $this->XINRegisterRule('BOLD_Retrieval_Scan_done_date', array('BOLD_Retrieval_Scan_done{@}=={@}Complete|Partial', 'BOLD_Retrieval_Scan_done_date_status{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Retrieval_Scan_done_date_group');
        $this->XINRegisterRule('BOLD_Retrieval_Scan_done_date_status', array('BOLD_Retrieval_Scan_done{@}=={@}Complete|Partial', 'BOLD_Retrieval_Scan_done_date{@}=={@}'), 'Required if sequence was acquired', 'BOLD_Retrieval_Scan_done_date_group');
        $this->form->addElement('select', "BOLD_Retrieval_number_attempts", "Number of scan attempts:", $this->oneToTen);
        $this->addTextAreaElement('BOLD_Retrieval_Comments', 'Comments', array('BOLD_Retrieval_Comments{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement('file', 'BOLD_Retrieval_physiological_data1', 'Upload the physiological data file 1(optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_physiological_data1_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Retrieval_physiological_data2', 'Upload the physiological data file 2 (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_physiological_data2_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');
        $this->form->addElement('file', 'BOLD_Retrieval_task', 'Upload the task file (optional)');
        $this->form->addElement('static', 'BOLD_Retrieval_task_file_name', $this->indent . '<span style="color:green; font-weight:bold">File uploaded: </span>');


        $this->form->addElement('header', null, 'Direction File');
        $this->form->addElement('static', 'coordinate_system', 'Coordinate system:');
        $this->form->addElement('static', 'normalization', 'Normalization:');
        
        for($i=0; $i < 65; $i++){
          $this->form->addElement('static', "vector{$i}", "Vector {$i}:");
        }

        $this->form->addElement('file', 'directions_file', 'Upload the directions file (optional)');
        $this->form->addElement("static", null, "</br>");
    
    } // End setupForm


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
              $this->_nullStatus(&$values);

              if(isset($values['Date_taken'])) {
                  $date = $values['Date_taken'];
                  $values['Date_taken'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
                  $this->_saveCandidateAge(&$values);
              }
              
              if(isset($values['T1_Scan_done_date'])) {
                  $date = $values['T1_Scan_done_date'];
                  $values['T1_Scan_done_date'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
              }
              
              if(isset($values['FLAIR_Scan_done_date'])) {
                  $date = $values['FLAIR_Scan_done_date'];
                  $values['FLAIR_Scan_done_date'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
              }
              
              if(isset($values['Fieldmap_Scan_done_date'])) {
                  $date = $values['Fieldmap_Scan_done_date'];
                  $values['Fieldmap_Scan_done_date'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
              }

              if(isset($values['DTI64_Scan_done_date'])) {
                  $date = $values['DTI64_Scan_done_date'];
                  $values['DTI64_Scan_done_date'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
              }

              if(isset($values['BOLD_Encoding_Enrollment_Scan_done_date'])) {
                  $date = $values['BOLD_Encoding_Enrollment_Scan_done_date'];
                  $values['BOLD_Encoding_Enrollment_Scan_done_date'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
              }

              if(isset($values['BOLD_Retrieval_Enrollment_Scan_done_date'])) {
                  $date = $values['BOLD_Retrieval_Enrollment_Scan_done_date'];
                  $values['BOLD_Retrieval_Enrollment_Scan_done_date'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
              }

              if(isset($values['BOLD_Resting_Scan_done_date'])) {
                  $date = $values['BOLD_Resting_Scan_done_date'];
                  $values['BOLD_Resting_Scan_done_date'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
              }

              if(isset($values['BOLD_Encoding_Scan_done_date'])) {
                  $date = $values['BOLD_Encoding_Scan_done_date'];
                  $values['BOLD_Encoding_Scan_done_date'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
              }

              if(isset($values['High_res_T1W_TI_Scan_done_date'])) {
                  $date = $values['High_res_T1W_TI_Scan_done_date'];
                  $values['High_res_T1W_TI_Scan_done_date'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
              }

              if(isset($values['High_res_T1W_Scan_done_date'])) {
                  $date = $values['High_res_T1W_Scan_done_date'];
                  $values['High_res_T1W_Scan_done_date'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
              }

              if(isset($values['BOLD_Retrieval_Scan_done_date'])) {
                  $date = $values['BOLD_Retrieval_Scan_done_date'];
                  $values['BOLD_Retrieval_Scan_done_date'] = sprintf("%04d-%02d-%02d", $date['Y'], $date['M'], $date['d']);
              }
              
              if(isset($values['wait_time'])) {
                  $time = $values['wait_time'];
                  $values['wait_time'] = sprintf("%02d:%02d:00", $time['H'], $time['i']);
              }
              
              if(isset($values['total_duration'])) {
                  $time = $values['total_duration'];
                  $values['total_duration'] = sprintf("%02d:%02d:00", $time['H'], $time['i']);
              }
              
              //print_r($values['wait_time']);
              $uploadFiles = array('1'=>'BOLD_Encoding_Enrollment_physiological_data1', '2'=>'BOLD_Encoding_Enrollment_physiological_data2', '3'=>'BOLD_Encoding_Enrollment_task', '4'=>'BOLD_Retrieval_Enrollment_physiological_data1', '5'=>'BOLD_Retrieval_Enrollment_physiological_data2', '6'=>'BOLD_Retrieval_Enrollment_task', '7'=>'BOLD_Resting_physiological_data1', '8'=>'BOLD_Resting_physiological_data2', '9'=>'BOLD_Encoding_physiological_data1', '10'=>'BOLD_Encoding_physiological_data2', '11'=>'BOLD_Encoding_task', '12'=>'BOLD_Retrieval_physiological_data1', '13'=>'BOLD_Retrieval_physiological_data2', '14'=>'BOLD_Retrieval_task', '15'=>'directions_file');
         // print_r($this->uploadFiles);  
              foreach ($uploadFiles as $f=>$v) {
                if(isset($values["{$v}"]) && !empty($values["{$v}"]['name'])) {

           //   if(isset($values['BOLD_Encoding_Enrollment_physiological_data1']) && !empty($values['BOLD_Encoding_Enrollment_physiological_data1']['name'])) {
                require_once "File_Upload.class.inc";
                $file=new File_Upload;

                //pass the existing form ($form) by reference to File_Upload, and register the file_upload field names being used.
                $file->registerForm($this->form);

                //Tell File_Upload what file handlers to use.
                $file->setFileHandler($v, &$this);
//                $file->setFileHandler("directions_file", &$this);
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
//              unset($values['candID'], $values['sessionID'], $values['commentID'], $values['test_name'], $values['page'], $values['fire_away'], $values['subtest'], $values['MAX_FILE_SIZE'], $values['directions_file']);
                unset($values['candID'], $values['sessionID'], $values['commentID'], $values['test_name'], $values['page'], $values['fire_away'], $values['subtest'], $values['MAX_FILE_SIZE'], $values["{$v}"]); 
              $this->_save($values);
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
               
               for($j = 0; $j < 65; $j++){
                 if(!preg_match("/Vector\[{$j}\]\s*=\s*\(\s*(\-?[\d\.]+)\s*,\s*(\-?[\d\.]+)\s*,\s*(\-?[\d\.]+)\s*\)/", $lines[$i++])){
                   echo("<font color='red'>Improper format: Can't find entry for vector {$j}.</font><BR>");
                   return false;
                 }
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
               //   'File_type' =>'directions',
                 // 'File_name' =>$file->getDestinationFilename(),
                  "{$fieldname}_file_name" => $file->getDestinationFilename(),
                  "{$fieldname}_file_type" => $fileType,
                  "{$fieldname}_data_dir" => $file->getDestinationDirectory()
                 // 'Data_dir'  =>$file->getDestinationDirectory()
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
              
              for($j = 0; $j < 65; $j++){
                  $matches = array();
                  if(preg_match("/Vector\[{$j}\]\s*=\s*\(\s*(\-?[\d\.]+)\s*,\s*(\-?[\d\.]+)\s*,\s*(\-?[\d\.]+)\s*\)/", $lines[$i++], $matches)){
                  $values["vector{$j}_x"] = $matches[1];
                  $values["vector{$j}_y"] = $matches[2];
                  $values["vector{$j}_z"] = $matches[3];
                  
                  $vector_x = number_format($values["vector{$j}_x"], 5);
                  $vector_y = number_format($values["vector{$j}_y"], 5);
                  $vector_z = number_format($values["vector{$j}_z"], 5);
                  
                  $this->localDefaults["vector{$j}"] = "({$vector_x}, {$vector_y}, {$vector_z})";
                }else{
                  return false;
                }
              }
              }

              $db=& Database::singleton();

    ///Setting trackchanges to false because getting error messages
    $db->_trackChanges = false;
    ////////////////////////////////////////////////////////////////

              $result = $db->update($this->testName, $values, array('CommentID'=>$args['CommentID']));
              if($this->isError($result)) {
                  print $result->getMessage();
                  return $this->raiseError('Could not save to database');
              }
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
              $output=$args['candID']."/";
              return $output;
          }
}
?>
