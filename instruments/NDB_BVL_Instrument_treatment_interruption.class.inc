<?php
require_once('RequiredIf.inc');

class NDB_BVL_Instrument_treatment_interruption extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    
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
		$this->testName = "treatment_interruption";           // test_names.Test_name
		$this->table = 'treatment_interruption';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken", "1_form_completed_date","1_interruption_from_date","1_interruption_to_date","1_nurse_1_date","1_nurse_2_date","1_physician_date","2_form_completed_date","2_interruption_from_date","2_interruption_to_date","2_nurse_1_date","2_nurse_2_date","2_physician_date","3_form_completed_date","3_interruption_from_date","3_interruption_to_date","3_nurse_1_date","3_nurse_2_date","3_physician_date","4_form_completed_date","4_interruption_from_date","4_interruption_to_date","4_nurse_1_date","4_nurse_2_date","4_physician_date","5_form_completed_date","5_interruption_from_date","5_interruption_to_date","5_nurse_1_date","5_nurse_2_date","5_physician_date","6_form_completed_date","6_interruption_from_date","6_interruption_to_date","6_nurse_1_date","6_nurse_2_date","6_physician_date","7_form_completed_date","7_interruption_from_date","7_interruption_to_date","7_nurse_1_date","7_nurse_2_date","7_physician_date","8_form_completed_date","8_interruption_from_date","8_interruption_to_date","8_nurse_1_date","8_nurse_2_date","8_physician_date","9_form_completed_date","9_interruption_from_date","9_interruption_to_date","9_nurse_1_date","9_nurse_2_date","9_physician_date","10_form_completed_date","10_interruption_from_date","10_interruption_to_date","10_nurse_1_date","10_nurse_2_date","10_physician_date");

                $config =& NDB_Config::singleton();
                $this->dateOptions = array(
                'language' => 'en',
                'format'   => 'YMd',
                'minYear'  => $config->getSetting('startYear'),
                'maxYear'  => $config->getSetting('endYear'),
                'addEmptyOption' => true,
                'emptyOptionValue' => null
                );

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', '1_form_completed_date');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'Examiner');
		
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
		if(ereg("treatment_interruption(_page[0-9]+)",$this->page,$matches)){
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
		$this->form->addElement('header', 'instrument_title', "Treatment Interruption");

        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
		// automatically adds examiner & date of administration
		$this->_addMetadataFields();
		
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");
	}

	function _page1(){
		
		$this->form->addElement('header', 'instrument_title', "Treatment Interruption Form");
        	$this->form->addElement("static", null, "</br>");
        	$this->form->addElement("static", null, "</br>");

                $db =& Database::singleton();
                $result = $db->pselect("select PSCID,CandID from candidate", array());

                for ($i = 1; $i <= 10; $i++) {
                                $this->form->addElement('header', 'instrument_title', "Treatment Interruption $i");

                                $this->addDateElement("{$i}_form_completed", '<b>A.</b> Date form completed: ', $this->dateOptions);
                                $this->form->addElement("static", null, "</br>");
                                $this->form->addElement("static", null, "<b>B.</b> Interruption");
                                $this->addDateElement("{$i}_interruption_from", $this->indent . $this->indent . 'From: ', $this->dateOptions);
                                $this->addDateElement("{$i}_interruption_to", $this->indent . $this->indent . 'To: ', $this->dateOptions);
                                $this->form->addElement("static", null, "</br>");
                                $this->form->addElement("static", null, $this->indent . "2. Reason for interruption of study treatment (check all that apply)");
                                $this->form->addElement("static", null, $this->indent . $this->indent . "a) Adverse event(s) (specify event)");
                                $adverseRange = array_combine(range(0, 25), range(0, 25));
                                $adverseSelect = array(null=>"") + ($adverseRange) + array("not_answered" => "Not Answered");
                                $this->form->addElement("select", "{$i}_adverse_interrupt_1", $this->indent . $this->indent . $this->indent . "1. ", $adverseSelect);
                                $this->form->addElement("select", "{$i}_adverse_interrupt_2", $this->indent . $this->indent . $this->indent . "2. ", $adverseSelect);
                                $this->form->addElement("select", "{$i}_adverse_interrupt_3", $this->indent . $this->indent . $this->indent . "3. ", $adverseSelect);
                                $this->form->addElement("select", "{$i}_adverse_interrupt_4", $this->indent . $this->indent . $this->indent . "4. ", $adverseSelect);
                                $this->form->addElement("static", null, $this->indent . $this->indent . "b) Participant taking proscribed medication (s) (specify medication)");
                                $proscribedMedicationGroup = array(null=>"", "nsai_pr_ac"=>"Non-steroidal Anti-inflammatory, Pain relieving, or Aspirin containing", "anticoagulant_antiplatelet"=>"Anticoagulant / Antiplatelet", "systemic_corticosteroids"=>"Systemic Corticosteroids", "corticosteroids_inhalator"=>"Corticosteroids Inhalator", "antibiotics"=>"Antibiotics", "other"=>"Other", "not_answered" => "Not Answered");
                                $this->form->addElement("select", "{$i}_proscribed_medication_group_1", $this->indent . $this->indent . $this->indent . "1. Group (taken from Current Medication Use form)", $proscribedMedicationGroup);
                                $this->addTextAreaElement("{$i}_proscribed_medication_1", $this->indent . $this->indent . $this->indent . $this->indent . 'Specify', array("{$i}_proscribed_medication_1{@}=={@}NEVER_REQUIRED"));
                                $this->form->addElement("select", "{$i}_proscribed_medication_group_2", $this->indent . $this->indent . $this->indent . "2. Group (taken from Current Medication Use form)", $proscribedMedicationGroup);
                                $this->addTextAreaElement("{$i}_proscribed_medication_2", $this->indent . $this->indent . $this->indent . $this->indent . 'Specify', array("{$i}_proscribed_medication_2{@}=={@}NEVER_REQUIRED"));
                                $this->form->addElement("select", "{$i}_proscribed_medication_group_3", $this->indent . $this->indent . $this->indent . "3. Group (taken from Current Medication Use form)", $proscribedMedicationGroup);
                                $this->addTextAreaElement("{$i}_proscribed_medication_3", $this->indent . $this->indent . $this->indent . $this->indent . 'Specify', array("{$i}_proscribed_medication_3{@}=={@}NEVER_REQUIRED"));
                                $this->form->addElement("select", "{$i}_proscribed_medication_group_4", $this->indent . $this->indent . $this->indent . "4. Group (taken from Current Medication Use form)", $proscribedMedicationGroup);
                                $this->addTextAreaElement("{$i}_proscribed_medication_4", $this->indent . $this->indent . $this->indent . $this->indent . 'Specify', array("{$i}_proscribed_medication_4{@}=={@}NEVER_REQUIRED"));
                                $this->form->addElement("static", null, $this->indent . $this->indent . "c) Other reason (s) (specify)");
                                $this->addTextAreaElement("{$i}_interruption_reason_other_1", $this->indent . $this->indent . $this->indent . $this->indent . '1.', array("{$i}_interruption_reason_other_1{@}=={@}NEVER_REQUIRED"));
                                $this->addTextAreaElement("{$i}_interruption_reason_other_2", $this->indent . $this->indent . $this->indent . $this->indent . '2.', array("{$i}_interruption_reason_other_2{@}=={@}NEVER_REQUIRED"));

                                $this->form->addElement("static", null, "</br>");
                                $treatmentTermination = array(null=>"", "yes"=>"Yes", "no"=>"No", "dont_know"=>"Don't know", "not_answered"=>"Not Answered");
                                $this->form->addElement("select", "{$i}_treatment_termination", $this->indent . "3. Will study treatment be terminated for remainder of study (check only one)", $treatmentTermination);

                                $this->form->addElement("static", null, "</br>");
                                $drugCollection = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
                                $this->form->addElement("select", "{$i}_drug_collection", $this->indent . "4. Was all study drug collected from the participant at this time:", $drugCollection);

                                $this->form->addElement("static", null, "</br>");
                                $db->select("SELECT examinerID, full_name FROM examiners ORDER BY full_name", $results);
                                $examiners = array(''=>'');
                                if(is_array($results) && !empty($results)) {
                                                foreach($results AS $row) {
                                                                $examiners[$row['examinerID']] = $row['full_name'];
                                                }
                                }
                                $this->form->addElement("select", "{$i}_nurse_1", $this->indent . "5. Nurse name", $examiners);
                                $this->addDateElement("{$i}_nurse_1", $this->indent . $this->indent . 'Date', $this->dateOptions);
                                $this->form->addElement("static", null, "</br>");
                                $this->form->addElement("select", "{$i}_nurse_2", $this->indent . "6. Assurance of review", $examiners);
                                $this->addDateElement("{$i}_nurse_2", $this->indent . $this->indent . 'Date', $this->dateOptions);

                                $this->form->addElement("static", null, "</br>");
                                $physicians = array(null=>"", "dr_breitner"=>"Dr Breitner", "dr_etienne"=>"Dr Etienne", "dr_rosa_net"=>"Dr Rosa-Neto", "not_answered" => "Not Answered");
                                $this->form->addElement("select", "{$i}_physician", $this->indent . "Physician name: ", $physicians);
                                $this->addDateElement("{$i}_physician", $this->indent . $this->indent . 'Date', $this->dateOptions);

                                $this->form->addElement("static", null, "</br>");

                                if ($i > 1) {
                                                $this->XINRegisterRule("{$i}_form_completed_date", array("{$i}_form_completed_date{@}=={@}NEVER_REQUIRED"));
                                                $this->XINRegisterRule("{$i}_interruption_from_date", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_interruption_from_date_group");
                                                $this->XINRegisterRule("{$i}_interruption_to_date", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_interruption_to_date_group");
                                                $this->XINRegisterRule("{$i}_adverse_interrupt_1", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_adverse_interrupt_1");
                                                $this->XINRegisterRule("{$i}_adverse_interrupt_2", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_adverse_interrupt_2");
                                                $this->XINRegisterRule("{$i}_adverse_interrupt_3", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_adverse_interrupt_3");
                                                $this->XINRegisterRule("{$i}_adverse_interrupt_4", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_adverse_interrupt_4");
                                                $this->XINRegisterRule("{$i}_proscribed_medication_group_1", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_proscribed_medication_group_1");
                                                $this->XINRegisterRule("{$i}_proscribed_medication_group_2", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_proscribed_medication_group_2");
                                                $this->XINRegisterRule("{$i}_proscribed_medication_group_3", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_proscribed_medication_group_3");
                                                $this->XINRegisterRule("{$i}_proscribed_medication_group_4", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_proscribed_medication_group_4");
                                                $this->XINRegisterRule("{$i}_treatment_termination", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_treatment_termination");
                                                $this->XINRegisterRule("{$i}_drug_collection", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_drug_collection");
                                                $this->XINRegisterRule("{$i}_nurse_1", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_nurse_1");
                                                $this->XINRegisterRule("{$i}_nurse_1_date", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_nurse_1_date_group");
                                                $this->XINRegisterRule("{$i}_nurse_2", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_nurse_2");
                                                $this->XINRegisterRule("{$i}_nurse_2_date", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_nurse_2_date_group");
                                                $this->XINRegisterRule("{$i}_physician", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_physician");
                                                $this->XINRegisterRule("{$i}_physician_date", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_physician_date_group");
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

        function score()
        {

        if($this->_determineDataEntryCompletionStatus() == "Incomplete") 
                return;

        }

}
?>

