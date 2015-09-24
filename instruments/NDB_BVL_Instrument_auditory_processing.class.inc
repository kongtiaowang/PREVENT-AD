<?php

require_once('RequiredIf.inc');

class NDB_BVL_Instrument_auditory_processing extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $scoreLabels = array(
        "worse_ear_0db",
        "worse_ear_minus10db",
        "ssiicm_minus10db_r_l",
        "dsi_r_l",
        "dsi_ear_difference",
        "worse_ear_dsi",
        );

	/*

	INSERT INTO test_names VALUES ('', 'auditory_processing', 'Auditory Processing', '1', NULL);

	INSERT INTO instrument_subtests VALUES('', 'auditory_processing', 'auditory_processing_page1', 'Auditory Processing', 1);

	INSERT INTO test_battery VALUES ('', 'auditory_processing', '18000', '33000', 'Y', 'Visit', NULL, 'BL', NULL, '2');
        INSERT INTO test_battery VALUES ('', 'auditory_processing', '18000', '33000', 'Y', 'Visit', NULL, 'FU', NULL, '2');

	*/

	/**
	 * Array of column names to be ignored by the double data entry conflict detector.
	 */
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
		$this->testName = "auditory_processing";           // test_names.Test_name
		$this->table = 'auditory_processing';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', 'diagnosed_impairment');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'Examiner', 'comments'); 
		
	    $this->localDefaults = array_merge($this->localDefaults, array());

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
		if(ereg("auditory_processing(_page[0-9]+)",$this->page,$matches)){
			call_user_method($matches[1], &$this);
		} else {
			$this->_main();
		}

		//Defines the call back function for HTML Quickform to use when validating the form.
		$this->form->addFormRule(array(&$this,'XINValidate'));
	}

	/**
    * generates the main page of the form.
    *
    * @return void
    * @access private
    *
    */
	function _main(){
		// display test name
	$this->form->addElement('header', 'instrument_title', "Auditory Processing");
        $this->form->addElement("static", null, "</br>");

		// automatically adds examiner & date of administration
        $this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");

		$config =& NDB_Config::singleton();
	        $this->dateOptions = array(
        	'language' => 'en',
        	'format'   => 'YMd',
        	'minYear'  => $config->getSetting('startYear'),
        	'maxYear'  => $config->getSetting('endYear'),
        	'addEmptyOption' => true,
        	'emptyOptionValue' => null
	    	);

	}

	function _page1(){

	$this->form->addElement("header", null, "Auditory Processing");
        $this->form->addElement("static", null, "</br>");

        $this->addTextElement("visit_administered", "At what point  was this test administered?<br>Please input the Visit Label");

        $diagnosed_impairment = array(null=>"", "yes"=>"Yes", "no"=>"No", "tinnitus"=>"Tinnitus", "yes_tinnitus"=>"Yes+Tinnitus", "not_answered"=>"Not Answered");
        $this->form->addElement("select", "diagnosed_impairment", "Diagnosed hearing impairment?", $diagnosed_impairment);
        $ear_diagnosed_impairment = array(null=>"", "left"=>"Left", "right"=>"Right", "both"=>"Both", "dont_know"=>"Don't know", "not_answered"=>"Not Answered");
        $this->form->addElement("select", "diagnosed_impairment_ear", "If yes, which ear impaired?", $ear_diagnosed_impairment);
        $this->XINRegisterRule("diagnosed_impairment_ear", array("diagnosed_impairment{@}=={@}yes|yes_tinnitus"), "Required if specified 'Yes' or 'Yes+Tinnitus'");
        $this->form->addElement("select", "diagnosed_impairment_tinnitus", "If tinnitus, which ear?", $ear_diagnosed_impairment);
        $this->XINRegisterRule("diagnosed_impairment_tinnitus", array("diagnosed_impairment{@}=={@}tinnitus|yes_tinnitus"), "Required if specified 'Tinnitus' or 'Yes+Tinnitus'");

        $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
        $this->form->addElement("select", "hearing_aid", "Hearing aid?", $yesNo);
        $this->form->addElement("select", "subjective_hearing_impairment", "Subjective hearing impairment?", $yesNo);
        $this->form->addElement("select", "subjective_processing_impairment", "Subjective processing in noise impairment?", $yesNo);

        $passFail = array(null=>"", "1"=>"Pass", "0"=>"Fail", "not_answered"=>"Not Answered");
        $this->form->addElement("select", "500_hz_l", "500 Hz L", $passFail);
        $this->form->addElement("select", "500_hz_r", "500 Hz R", $passFail);
        $this->form->addElement("select", "1000_hz_l", "1000 Hz L", $passFail);
        $this->form->addElement("select", "1000_hz_r", "1000 Hz R", $passFail);
        $this->form->addElement("select", "4000_hz_l", "4000 Hz L", $passFail);
        $this->form->addElement("select", "4000_hz_r", "4000 Hz R", $passFail);

        $multiple5 = array(null=>"", "30"=>"30", "35"=>"35", "40"=>"40", "45"=>"45", "50"=>"50", "55"=>"55", "60"=>"60", "65"=>"65", "70"=>"70", "75"=>"75", "80"=>"80", "85"=>"85", "not_answered"=>"Not Answered"); 
        $multiple10 = array(null=>"", "0"=>"0", "10"=>"10", "20"=>"20", "30"=>"30", "40"=>"40", "50"=>"50", "60"=>"60", "70"=>"70", "80"=>"80", "90"=>"90", "100"=>"100", "not_answered"=>"Not Answered");
        $this->form->addElement("select", "comfortable_db_level_r", "Comfortable dB Level R", $multiple5);
        $this->form->addElement("select", "right_sentences_percentage", "Right Sentences Percentage", $multiple10);
        $this->form->addElement("select", "comfortable_db_level_l", "Comfortable dB Level L", $multiple5);
        $this->form->addElement("select", "left_sentences_percentage", "Left Sentences Percentage", $multiple10);

        $multiple1 = array(null=>"", "0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9"=>"9", "10"=>"10", "not_answered"=>"Not Answered");
        $this->form->addElement("select", "ssiicm_plus10db_r", "SSIICM +10dB R", $multiple1);
        $this->form->addElement("select", "ssiicm_0db_r", "SSIICM 0dB R", $multiple1);
        $this->form->addElement("select", "ssiicm_minus10db_r", "SSIICM -10dB R", $multiple1);
        $this->form->addElement("select", "ssiicm_plus10db_l", "SSIICM +10dB L", $multiple1);
        $this->form->addElement("select", "ssiicm_0db_l", "SSIICM 0dB L", $multiple1);
        $this->form->addElement("select", "ssiicm_minus10db_l", "SSIICM -10dB L", $multiple1);

        $multiple1to20 = array(null=>"", "0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9"=>"9", "10"=>"10", "11"=>"11", "12"=>"12", "13"=>"13", "14"=>"14", "15"=>"15", "16"=>"16", "17"=>"17", "18"=>"18", "19"=>"19", "20"=>"20", "not_answered"=>"Not Answered");
        $this->form->addElement("select", "dsi_total_20", "DSI total on 20", $multiple1to20);
        $this->form->addElement("select", "dsi_r", "DSI R", $multiple1);
        $this->form->addElement("select", "dsi_l", "DSI L", $multiple1);

        //computed scores
        $this->form->addElement("static", "worse_ear_0db", "<b>Worse ear score 0dB</b>");
        $this->form->addElement("static", "worse_ear_minus10db", "<b>Worse ear score -10dB</b>");
        $this->form->addElement("static", "ssiicm_minus10db_r_l", "<b>SSIICM -10dB R-L</b>");
        $this->form->addElement("static", "dsi_r_l", "<b>DSI R - L</b>");
        $this->form->addElement("static", "dsi_ear_difference", "<b>DSI ear difference</b>");
        $this->form->addElement("static", "worse_ear_dsi", "<b>Worse ear score DSI</b>");

        $this->form->addElement("textarea", "comments", "Comments:", array('cols'=>25, 'rows'=>4));
        $this->XINRegisterRule("comments", array("{comments}{@}=={@}NEVER_REQUIRED"));

        }
	
    function score() {

        if($this->_determineDataEntryCompletionStatus() == "Incomplete") 
            return;

        //null scores
        $this->_nullScores($this->scoreLabels);

        //get the saved scores
        $db =& Database::singleton();
        if(PEAR::isError($db)) {
            return PEAR::raiseError ("Could not connect to database".$db->getMessage());
        }

        $result = $db->pselectRow("SELECT ssiicm_0db_r, ssiicm_0db_l, ssiicm_minus10db_r, ssiicm_minus10db_l, dsi_r, dsi_l FROM $this->table where CommentID=:cid", array('cid'=>$this->getCommentID()));

        if ($result['ssiicm_0db_r'] != "not_answered" && $result['ssiicm_0db_l'] != "not_answered") {
            $scores['worse_ear_0db'] = $result['ssiicm_0db_r'] < $result['ssiicm_0db_l'] ? $result['ssiicm_0db_r'] : $result['ssiicm_0db_l'];
        }
        if ($result['ssiicm_minus10db_r'] != "not_answered" && $result['ssiicm_minus10db_l'] != "not_answered") {
            $scores['worse_ear_minus10db'] = $result['ssiicm_minus10db_r'] < $result['ssiicm_minus10db_l'] ? $result['ssiicm_minus10db_r'] : $result['ssiicm_minus10db_l'];
            $scores['ssiicm_minus10db_r_l'] = $result['ssiicm_minus10db_r'] - $result['ssiicm_minus10db_l'];
        }
        if ($result['dsi_r'] != "not_answered" && $result['dsi_l'] != "not_answered") {
            $scores['dsi_r_l'] = $result['dsi_r'] - $result['dsi_l'];
            $scores['dsi_ear_difference'] = abs($scores['dsi_r_l']);
            $scores['worse_ear_dsi'] = $result['dsi_r'] < $result['dsi_l'] ? $result['dsi_r'] : $result['dsi_l'];
        }


        // save scores
        if (isset($scores)) {
         $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));
         if($db->isError($resultScores)) {
            return PEAR::raiseError("Could not save total score: ". $resultScores->getMessage());
         }
        }

    }

        function nextPage()
        {
                $db =& Database::singleton();
                $record = $db->select("SELECT subtest_name from instrument_subtests where test_name like '%$this->testName%'");
                $thisPage = substr($_REQUEST['subtest'], -1);
                $nextPage = $thisPage + 1;
                $size = sizeof($record);

                if ($thisPage < $size)
                {
                        $url = "main.php?test_name=".$this->testName."&candID=".$_REQUEST['candID']."&sessionID=".$_REQUEST['sessionID']."&commentID=".$this->commentID."&subtest=".$this->testName."_page".$nextPage;
                        $this->form->addElement("link", null, "", $url, $this->indent . $this->indent . $this->indent . $this->indent .$this->indent .$this->indent .$this->indent . "Next Page (is this page saved?)");
                }
        }
}
?>
