<?php

class NDB_BVL_Instrument_adverse_events extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

	var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
        var $dateAccuracy = array(null=>"", "actual"=>"Actual", "guess"=>"Guess");

	/*
	INSERT INTO test_names VALUES ('', 'adverse_events', 'Adverse Events Form', '0', '1', NULL);

	INSERT INTO instrument_subtests VALUES('', 'adverse_events', 'adverse_events_page1', 'Adverse Events', 1);

	INSERT INTO test_battery VALUES ('', 'inclusion_exclusion', '150', '210', 'Y', 'Screening', '1');
	INSERT INTO test_battery VALUES ('', 'inclusion_exclusion', '300', '420', 'Y', 'Screening', '2');
	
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

	function setup($commentID = NULL, $page = NULL){
		$this->formType="XIN";
		$this->form = new LorisForm('test_form');
		$this->page = $page;            // page label (number or
		// string - used by
		// user-defined child classes)

		// set the object properties
		$this->testName = "adverse_events";           // test_names.Test_name
		$this->table = 'adverse_events';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken", '1_start_date', '1_end_date', '2_start_date', '2_end_date', '3_start_date', '3_end_date', '4_start_date', '4_end_date', '5_start_date', '5_end_date', '6_start_date', '6_end_date', '7_start_date', '7_end_date', '8_start_date', '8_end_date', '9_start_date', '9_end_date', '10_start_date', '10_end_date', '11_start_date', '11_end_date', '12_start_date', '12_end_date', '13_start_date', '13_end_date', '14_start_date', '14_end_date', '15_start_date', '15_end_date', '16_start_date', '16_end_date', '17_start_date', '17_end_date', '18_start_date', '18_end_date', '19_start_date', '19_end_date', '20_start_date', '20_end_date', '21_start_date', '21_end_date', '22_start_date', '22_end_date', '23_start_date', '23_end_date', '24_start_date', '24_end_date', '25_start_date', '25_end_date');

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_event');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate');

		$this->localDefaults = array_merge($this->localDefaults, array());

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
/*                $result_pt = $db->pselect("SELECT PT_ID, PT_DESCRIPTION FROM meddra_pt", array());
                foreach ($result_pt as $key => $value) {
//                    $string = "".$value['PT_ID']."";
//$a["label"] = $value['PT_DESCRIPTION'];
//$a["value"] = $value['PT_ID'];
//echo json_encode($a);
//$this->pt[] = $a;
//                    $this->pt[$value['PT_ID']] = $value['PT_DESCRIPTION'];
                }
                $this->pt = array_merge(array(null=>""), $this->pt);
//print_r($this->pt);
//echo json_encode($this->pt);
                $result_soc = $db->pselect("SELECT SOC_ID, SOC_DESCRIPTION FROM meddra_soc", array());
                foreach ($result_soc as $key => $value) {
// these keys are still numeric...need to fix!
                    $this->soc[$value['SOC_ID']] = $value['SOC_DESCRIPTION'];
                }
                $this->soc = array_merge(array(null=>""), $this->soc);
*/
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
		if(preg_match("/adverse_events(_page[0-9]+)/",$this->page,$matches)){
			call_user_func(array($this, $matches[1]));
		} else {
			$this->_main();
		}

                $this->form->addElement("static", null, "<script src='/AE.js'></script>");
                $this->form->addElement("static", null, "<link rel='stylesheet' href='/AE.css'>");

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
		$this->form->addElement('header', 'instrument_title', "Adverse Event Tracking Log/Unscheduled visit info");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");


		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
        $this->form->addElement("static", null, "</br>");

	}

        function generateDisplayFields($pageNumber) {

                $this->form->addElement('header', 'instrument_title', "Adverse Event Tracking Log/Unscheduled visit info");
                $this->form->addElement("static", null, "</br>");
                $this->form->addElement("static", null, "</br>");
                $this->form->addElement("static",'event_comments', "Please use this space to describe the nature of the AE(s) and/or the reason for the unscheduled visit");
                $this->form->addElement("static",'ae_no_end_date', "Adverse events without an end date");
                $this->form->addElement("static", null, "</br>");

                $end = $pageNumber * 10 + 1;
                $start = $end - 10;

		for ($i = $start; $i<$end; $i++)
		{
			$this->form->addElement("header",null, "Adverse Event $i");
			$this->addTextAreaElement("{$i}_event", "$i. Adverse Event");
			$this->addDateElement("{$i}_start_date", $this->indent . "Start Date", $this->dateOptions);
                        $this->form->addElement("select", "{$i}_start_date_accuracy", $this->indent . "Start Date Accuracy", $this->dateAccuracy);
			$this->addDateElement("{$i}_end_date", $this->indent . "End Date", $this->dateOptions);
                        $this->form->addElement("select", "{$i}_end_date_accuracy", $this->indent . "End Date Accuracy", $this->dateAccuracy);
			$this->form->addElement("select", "{$i}_severity", $this->indent . "Severity", array(null=>"", "1_mild"=>"1 Mild", "2_moderate"=>"2 Moderate", "3_severe"=>"3 Severe", "not_answered"=>"Not Answered"));
			$this->form->addElement("select", "{$i}_SAE", $this->indent . "SAE?", $this->yesNo);
			$this->form->addElement("select", "{$i}_relationship", $this->indent . "Relationship", array(null=>"", "1_not_relate"=>"1 Not Related", "2_unlikely"=>"2 Unlikely", "4_possibly_related"=>"4 Possibly Related", "5_related"=>"5 Related", "not_answered"=>"Not Answered"));
			$this->addTextAreaElement("{$i}_action", $this->indent . "Action Taken");
			$this->form->addElement("select", "{$i}_reported", $this->indent . "Reported IRB?", $this->yesNo);
			$this->addDateElement("{$i}_date_reported", $this->indent . "Date reported if applicable", $this->dateOptions);
        		$this->form->addElement("static", null, "</br>");
				$this->XINRegisterRule("{$i}_date_reported_date", array("{$i}_reported{@}=={@}yes"), "Required if reported", "{$i}_date_reported_date_group");
//                        $this->form->addElement("select", "{$i}_MEDDRA_PT_ID", $this->indent . "MEDDRA Preferred Term", $this->pt);
//TOODO:
                        $db =& Database::singleton();
                        $meddra_pt = $db->pselectOne("SELECT {$i}_meddra_pt from adverse_events where commentid=:cid", array("cid"=>$this->commentID));
                        $meddra_soc = $db->pselectOne("SELECT {$i}_meddra_soc from adverse_events where commentid=:cid", array("cid"=>$this->commentID));
                        $this->form->addElement("static", null, "<label for='{$i}_meddra_pt'>MEDDRA Preferred Term:&nbsp;</label>" . "<input name='{$i}_meddra_pt'>" . $meddra_pt);
                        $this->form->addElement("static", null, "<label for='{$i}_meddra_soc'>MEDDRA System Organ Class:&nbsp;</label>" . "<input name='{$i}_meddra_soc'>" . $meddra_soc);
/*                        $this->form->addElement("select", "{$i}_MEDDRA_SOC_ID", $this->indent . "MEDDRA System Organ Class", $this->soc);
*/                        $this->XINRegisterRule("{$i}_meddra_pt", array("{$i}_meddra_pt{@}=={@}NEVER_REQUIRED"));
                        $this->XINRegisterRule("{$i}_meddra_soc", array("{$i}_meddra_soc{@}=={@}NEVER_REQUIRED"));

			if ($i > 1)
			{
				$this->XINRegisterRule("{$i}_event", array("{$i}_event{@}=={@}NEVER_REQUIRED"));
				$this->XINRegisterRule("{$i}_start_date_date", array("{$i}_event{@}!={@}"), "Required if specified adverse event", "{$i}_start_date_date_group");
                                $this->XINRegisterRule("{$i}_start_date_accuracy", array("{$i}_start_date_accuracy{@}!={@}"), "Required if specified adverse event");
				$this->XINRegisterRule("{$i}_end_date_date", array("{$i}_event{@}!={@}"), "Required if specified adverse event", "{$i}_end_date_date_group");
                                $this->XINRegisterRule("{$i}_end_date_accuracy", array("{$i}_end_date_accuracy{@}!={@}"), "Required if specified adverse event");
				$this->XINRegisterRule("{$i}_severity", array("{$i}_event{@}!={@}"), "Required if specified adverse event");
				$this->XINRegisterRule("{$i}_SAE", array("{$i}_SAE{@}!={@}"), "Required if specified adverse event");
				$this->XINRegisterRule("{$i}_relationship", array("{$i}_event{@}!={@}"), "Required if specified adverse event");
				$this->XINRegisterRule("{$i}_action", array("{$i}_event{@}!={@}"), "Required if specified adverse event", "{$i}_action_group");
				$this->XINRegisterRule("{$i}_reported", array("{$i}_event{@}!={@}"), "Required if specified adverse event");
//				$this->XINRegisterRule("{$i}_date_reported_date", array("{$i}_reported{@}=={@}yes"), "Required if reported", "{$i}_date_reported_date_group");	
			}
		}

        	$this->form->addElement("static", null, "</br>");

        }

        function _page1(){
            $this->generateDisplayFields(substr($this->page, -1));
        }

	function _page2(){
            $this->generateDisplayFields(substr($this->page, -1));
	}

	function _page3(){
            $this->generateDisplayFields(substr($this->page, -1));
	}

	function _page4(){
            $this->generateDisplayFields(substr($this->page, -1));
	}

	function _page5(){
            $this->generateDisplayFields(substr($this->page, -1));
	}

	function _page6(){
            $this->generateDisplayFields(substr($this->page, -1));
	}

	function _page7(){
            $this->generateDisplayFields(substr($this->page, -1));
	}

	function _page8(){
            $this->generateDisplayFields(substr($this->page, -1));
	}

	function _page9(){
            $this->generateDisplayFields(substr($this->page, -1));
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

        function _saveValues($values) {
            $timepoint =& TimePoint::singleton($this->getSessionID());
            $candidate =& Candidate::singleton($timepoint->getCandID());
            $this->_nullStatus($values);

            if(isset($values['Date_taken'])) {
                $this->_saveCandidateAge($values);
            }
            unset($values['candID'], $values['sessionID'], $values['commentID'], $values['test_name'], $values['page'], $values['fire_away'], $values['subtest'], $values['MAX_FILE_SIZE']);

            for ($i = 1; $i<91; $i++) {
                if ($values["{$i}_meddra_pt"] == "") {
                    unset($values["{$i}_meddra_pt"]);
                }
                if ($values["{$i}_meddra_soc"] == "") {
                    unset($values["{$i}_meddra_soc"]);
                }
            }
            $this->_save($values);
        }

        function score()
        {

        if($this->_determineDataEntryCompletionStatus() == "Incomplete")
                return;


        //null scores
        //$this->_nullScores($this->scoreLabels);

        //get the saved scores
        $db =& Database::singleton();

        //concat to event_comments field
        for ($i = 1; $i<91; $i++)
        {
                $query = "SELECT {$i}_event FROM $this->table WHERE CommentID = :cid";
                $result = array();
                $result = $db->pselectOne($query, array("cid"=>$this->commentID));
                if (!empty($result)) {
                        $scores["event_comments"] .= $result . ";";
                }

        }

        //concat to ae_no_end_date field
        for ($i = 1; $i<91; $i++)
        {
                $query = "SELECT {$i}_end_date_date_status FROM $this->table WHERE CommentID = :cid";
                $result = array();
                $result = $db->pselectOne($query, array("cid"=>$this->commentID));
                if ($result == 'not_answered') {
                        $scores["ae_no_end_date"] .= "Adverse event {$i};";
                }

        }



        // save scores
        $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));

        }



}
?>
