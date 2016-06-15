<?php
require_once('RequiredIf.inc');
require_once (__DIR__ . '/../../modules/drug_compliance/php/NDB_Form_drug_compliance.class.inc');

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
		$this->dateTimeFields=array("Date_taken");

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
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate');
		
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

                for ($i = 1; $i <= 30; $i++) {
                                $this->form->addElement('header', 'instrument_title', "Treatment Interruption $i");

                                $this->addDateElement("{$i}_form_completed", '<b>A.</b> Date form completed: ', $this->dateOptions);
                                $this->form->addElement("static", null, "</br>");
                                $this->form->addElement("static", null, "<b>B.</b> Interruption");
                                $this->addDateElement("{$i}_interruption_from", $this->indent . $this->indent . 'From: ', $this->dateOptions);
                                $this->addDateElement("{$i}_interruption_to", $this->indent . $this->indent . 'To: ', $this->dateOptions);
                                $this->form->addElement("static", null, "</br>");
                                $this->form->addElement("static", null, $this->indent . "2. Reason for interruption of study treatment (check all that apply)");
                                $this->form->addElement("static", null, $this->indent . $this->indent . "a) Adverse event(s) (specify event)");
                                $this->form->addElement("static", null, "Note: The event # should correspond to the respective adverse events form. For example, the reference to adverse events here within the Treatment Interruption form for NAPTI00 refers to the adverse events within NAPAE00.");
                                $adverseRange = array_combine(range(0, 50), range(0, 50));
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
                                $this->form->addElement("static", null, "Note: If 'No', and the Interruption To: date above is 'Not Answered', then it is not possible to calculate behavioral compliance.");


                                $this->form->addElement("static", null, "</br>");
                                $drugCollection = array(null=>"", "yes"=>"Yes", "no"=>"No", "not_answered"=>"Not Answered");
                                $this->form->addElement("select", "{$i}_drug_collection", $this->indent . "4. Was all study drug collected from the participant at this time:", $drugCollection);

                                $this->form->addElement("static", null, "</br>");

                                $this->XINRegisterRule("{$i}_adverse_interrupt_1", array("{$i}_adverse_interrupt_1{@}=={@}NEVER_REQUIRED"));
                                $this->XINRegisterRule("{$i}_adverse_interrupt_2", array("{$i}_adverse_interrupt_2{@}=={@}NEVER_REQUIRED"));
                                $this->XINRegisterRule("{$i}_adverse_interrupt_3", array("{$i}_adverse_interrupt_3{@}=={@}NEVER_REQUIRED"));
                                $this->XINRegisterRule("{$i}_adverse_interrupt_4", array("{$i}_adverse_interrupt_4{@}=={@}NEVER_REQUIRED"));
                                $this->XINRegisterRule("{$i}_proscribed_medication_group_1", array("{$i}_proscribed_medication_group_1{@}=={@}NEVER_REQUIRED"));
                                $this->XINRegisterRule("{$i}_proscribed_medication_group_2", array("{$i}_proscribed_medication_group_2{@}=={@}NEVER_REQUIRED"));
                                $this->XINRegisterRule("{$i}_proscribed_medication_group_3", array("{$i}_proscribed_medication_group_3{@}=={@}NEVER_REQUIRED"));
                                $this->XINRegisterRule("{$i}_proscribed_medication_group_4", array("{$i}_proscribed_medication_group_4{@}=={@}NEVER_REQUIRED"));

                                if ($i > 1) {
                                                $this->XINRegisterRule("{$i}_form_completed_date", array("{$i}_form_completed_date{@}=={@}NEVER_REQUIRED"));
                                                $this->XINRegisterRule("{$i}_interruption_from_date", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_interruption_from_date_group");
                                                $this->XINRegisterRule("{$i}_interruption_to_date", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_interruption_to_date_group");
                                                $this->XINRegisterRule("{$i}_adverse_interrupt_1", array("{$i}_adverse_interrupt_1{@}=={@}NEVER_REQUIRED"));
                                                $this->XINRegisterRule("{$i}_adverse_interrupt_2", array("{$i}_adverse_interrupt_2{@}=={@}NEVER_REQUIRED"));
                                                $this->XINRegisterRule("{$i}_adverse_interrupt_3", array("{$i}_adverse_interrupt_3{@}=={@}NEVER_REQUIRED"));
                                                $this->XINRegisterRule("{$i}_adverse_interrupt_4", array("{$i}_adverse_interrupt_4{@}=={@}NEVER_REQUIRED"));
                                                $this->XINRegisterRule("{$i}_proscribed_medication_group_1", array("{$i}_proscribed_medication_group_1{@}=={@}NEVER_REQUIRED"));
                                                $this->XINRegisterRule("{$i}_proscribed_medication_group_2", array("{$i}_proscribed_medication_group_2{@}=={@}NEVER_REQUIRED"));
                                                $this->XINRegisterRule("{$i}_proscribed_medication_group_3", array("{$i}_proscribed_medication_group_3{@}=={@}NEVER_REQUIRED"));
                                                $this->XINRegisterRule("{$i}_proscribed_medication_group_4", array("{$i}_proscribed_medication_group_4{@}=={@}NEVER_REQUIRED"));
                                                $this->XINRegisterRule("{$i}_treatment_termination", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_treatment_termination");
                                                $this->XINRegisterRule("{$i}_drug_collection", array("{$i}_form_completed_date{@}!={@}"), "Required if form was completed", "{$i}_drug_collection");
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

        function score() {

            if($this->_determineDataEntryCompletionStatus() == "Incomplete") 
                return;

            $db =& Database::singleton();

            $candid = $db->pselectOne("SELECT candid from treatment_interruption join flag using (commentid) join session on (flag.sessionid=session.id) where treatment_interruption.commentid='$this->commentID'",array());
            // only needs to recalculate using CandID + random related compliance ID
            $complianceID = $db->pselectRow("SELECT ID FROM drug_compliance WHERE CandID = $candid");
            if (!empty($complianceID)) {
                NDB_Form_drug_compliance::calculate($candid,$complianceID['ID']);
            }
/*
            $pscid = $db->pselectOne("SELECT PSCID FROM candidate WHERE candid={$candid}",array());
            $visit_label = $db->pselectOne("SELECT visit_label FROM flag join session on (flag.sessionid=session.id) AND flag.commentid='$this->commentID'",array());

            $completed = $db->pselectOne("SELECT drug_returned_date from drug_compliance where candid=$candid and visit_label='NAPFU24' and drug_returned_date!='0000-00-00' and drug_returned_date is not null and drug_returned_date!=''",array());
            if (!empty($completed)) {
                $startDate = $db->pselectOne("SELECT drug_issued_date from drug_compliance where candid=$candid and drug_issued_date!='0000-00-00' and drug_issued_date is not null and drug_issued_date!='' order by drug_issued_date asc",array());
                $lastDate = $completed;
                    if (!empty($lastDate) && !empty($startDate)) {
                        $datetime1 = new DateTime($startDate);
                        $datetime2 = new DateTime($lastDate);
                        $interval = $datetime1->diff($datetime2,true);

                        if ($visit_label == "NAPTI00") {
                            $ID = $db->pselectOne("SELECT ID FROM treatment_duration WHERE Candid=$candid AND Trial='Naproxen'",array());
                            if (!empty($ID)) {
                                $update = array('treatment_duration'=>$interval->days);
                                $success = $db->update("treatment_duration", $update, array('ID'=>$ID));
                            } else {
                                $insert = array('CandID'=>$candid,'Trial'=>'Naproxen','treatment_duration'=>$interval->days);
                                $success = $db->insert("treatment_duration", $insert);
                            }
                        }
                    }
            } else {
                for ($i = 1; $i <= 30; $i++) {
                    $termination = $db->pselectOne("SELECT {$i}_treatment_termination from treatment_interruption where CommentID='$this->commentID'",array());
                    if ($termination == 'yes') {
                        $lastDate = $db->pselectOne("SELECT {$i}_interruption_from_date from treatment_interruption where CommentID='$this->commentID'",array());
                        $startDate = $db->pselectOne("SELECT drug_issued_date from drug_compliance where candid=$candid and drug_issued_date!='0000-00-00' and drug_issued_date is not null and drug_issued_date!='' order by drug_issued_date asc",array());
                        if (!empty($lastDate) && !empty($startDate)) {
                            $datetime1 = new DateTime($startDate);
                            $datetime2 = new DateTime($lastDate);
                            $interval = $datetime1->diff($datetime2,true);

                            if ($visit_label == "NAPTI00") {
                                $ID = $db->pselectOne("SELECT ID FROM treatment_duration WHERE Candid=$candid AND Trial='Naproxen'",array());
                                if (!empty($ID)) {
                                    $update = array('treatment_duration'=>$interval->days);
                                    $success = $db->update("treatment_duration", $update, array('ID'=>$ID));
                                } else {
                                    $insert = array('CandID'=>$candid,'Trial'=>'Naproxen','treatment_duration'=>$interval->days);
                                    $success = $db->insert("treatment_duration", $insert);
                                }
                            }

                            break;
                        }
                    }
                }
            }
*/
        }

}
?>

