<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_enrollment extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;


	var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");

	/*
	INSERT INTO test_names VALUES ('', 'enrollment', 'Enrollment Visit', '0', '1', NULL);

	INSERT INTO instrument_subtests VALUES('', 'enrollment', 'enrollment_page1', 'Enrollment Visit', 1);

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

	function setup($commentID, $page){
		$this->formType="XIN";
		$this->form = new HTML_Quickform('test_form');
		$this->page = $page;            // page label (number or
		// string - used by
		// user-defined child classes)

		// set the object properties
		$this->testName = "enrollment";           // test_names.Test_name
		$this->table = 'enrollment';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_hospitalization');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID'); 
		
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
		if(ereg("enrollment(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Enrollment Visit");
        	$this->form->addElement("static", null, "</br>");


		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
        	$this->form->addElement("static", null, "</br>");


	}

	function _page1(){

    		$ages = array_combine(range(30, 110), range(30, 110));
    		$ages = array(null=>'') + $ages + array("not_answered"=>"Not Answered");
    		$education = array_combine(range(0, 30), range(0, 30));
    		$education = array(null=>'') + $education + array("not_answered"=>"Not Answered");

		$this->form->addElement("header", null, "Medical History");
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "1_hospitalization", "1. Since the date of the last visit, has the participant been hospitalized?", $this->yesNo);
	
		$url = "main.php?test_name=adverse_events&candID=".$_REQUEST['candID']."&sessionID=".$_REQUEST['sessionID']."&commentID=".$this->commentID;
		$this->form->addElement("link", null, $this->indent . "If yes, fill out AE and/or SAE form here >>> </i>", $url, "AE/SAE form");

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "2_disease_condition", "2. Since the date of the last visit, has the participant experienced any new disease/condition or has a pre-existing disease/condition worsened?", $this->yesNo);
		$this->form->addElement("link", null, $this->indent . "If yes, fill out AE and/or SAE form here >>> </i>", $url, "AE/SAE form");
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "3_blood", "3. Was blood collected at this visit?", $this->yesNo);
		$this->form->addElement("select", "4_urinalysis", "4. Was urine specimen (urinalysis by Chemstrip) collected at this visit?", $this->yesNo);
		$this->form->addElement("select", "glucose", $this->indent . "Glucose:", array(null=>"", "normal"=>"Normal", "50"=>"50mg/dl", "100"=>"100mg/dl", "250"=>"250mg/dl", "500"=>"500mg/dl", "1000"=>"1000mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));
		$this->form->addElement("select", "protein", $this->indent . "Protein:", array(null=>"", "negative"=>"Negative", "trace"=>"Trace", "30"=>"+30mg/dl", "100"=>"+100mg/dl", "500"=>"+500mg/dl", "not_done"=>"Not Done", "not_answered"=>"Not Answered"));

		$this->XINRegisterRule("glucose", array("4_urinalysis{@}=={@}yes"), "Required if urinalysis done");
		$this->XINRegisterRule("protein", array("4_urinalysis{@}=={@}yes"), "Required if urinalysis done");
		$this->form->addElement("select", "5_neuropsych", "5. Was Neuropsych testing performed at this visit?", $this->yesNo);
		$this->addTextAreaElement("5_RBANS", $this->indent . "RBANS score:", array("5_neuropsych{@}=={@}yes"), "Required if you specified 'yes'");
		$this->addTextAreaElement("5_AD8", $this->indent . "AD8 score:", array("5_neuropsych{@}=={@}yes"), "Required if you specified 'yes'");
		$this->addTextAreaElement("5_no_reason", $this->indent . "If no, reason", array("5_neuropsych{@}=={@}no"), "Required if you specified 'no'");
        	$this->form->addElement("static", null, "</br>");

		$this->form->addElement("header", null, "Neuroimaging Study");
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "7_neuroimaging_a", "7. A. Is participant willing to participate in the imaging study?", $this->yesNo);
		$this->form->addElement("select", "7_neuroimaging_b", $this->indent . "B. Has participant signed consent for the imaging study?", $this->yesNo);
		$this->form->addElement("select", "7_neuroimaging_c", $this->indent . "C. Did participant complete the Mock Scan?", $this->yesNo);
		$this->form->addElement("select", "7_neuroimaging_d", $this->indent . "D. Is participant willing to be scheduled for an MRI?", $this->yesNo);
        	$this->form->addElement("static", null, $this->indent . $this->indent . "If yes, appointment to be scheduled for MRI");
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("header", null, "Lumbar Puncture Study");
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "8_LP_a", "8. A. Has participant viewed the LP video?", $this->yesNo);
		$this->addTextAreaElement("8_LP_a_no_reason", $this->indent . $this->indent . "If no, reason", array("8_LP_a{@}=={@}no"), "Required if you specified 'no'");
		$this->form->addElement("select", "8_LP_b", $this->indent . "B. Is participant willing to participate in the lumbar puncture study?", $this->yesNo);
		$this->form->addElement("select", "8_LP_c", $this->indent . "C. Has participant signed consent for the lumbar puncture study?", $this->yesNo);
        	$this->form->addElement("static", null, $this->indent . $this->indent . "If yes, appointment to be scheduled for Lumbar Puncture");
        	$this->form->addElement("static", null, "</br>");

		$this->form->addElement("header", null, "Naproxen Prevention Trial");
        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "9_naproxen_a", "9. A. Is participant willing to participate in the naproxen pilot trial?", $this->yesNo);
		$this->form->addElement("select", "9_naproxen_b", $this->indent . "B. Has participant has signed consent for the naproxen pilot trial?", $this->yesNo);
        	$this->form->addElement("static", null, $this->indent . $this->indent . "If yes, appointment to be scheduled for Naproxen Pilot Trial");

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement("select", "10_risk_conditions", "10. Any condition that, in the opinion of the study physician, makes it medically inappropriate or risky for the participant to enroll in the trial?", $this->yesNo);
		$this->addDateElement("date_coordinator_review", $this->indent . "Date form reviewed by coordinator:");
		$this->addDateElement("date_physician_review", $this->indent . "Date form reviewed by study physician");
        	$this->form->addElement("static", null, "</br>");

		$url = "main.php?test_name=".$this->testName."&candID=".$_REQUEST['candID']."&sessionID=".$sessionid."&commentID=".$commentid."&subtest=".$_REQUEST['subtest'];
	//	$this->form->addElement("link", null, "Next", $url, 'Click here to verify or enter this data in the TSI');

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
