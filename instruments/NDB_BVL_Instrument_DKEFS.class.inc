<?php

class NDB_BVL_Instrument_DKEFS extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

	/*
	INSERT INTO test_names VALUES ('', 'inclusion_exclusion', 'Demographics', '0', '1');

	INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'handedness_page1', 'Exclusionary Factors', 1);
	INSERT INTO instrument_subtests VALUES('', 'inclusion_exclusion', 'handedness_page2', 'Medical History or MRI/Sedation', 2);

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
		$this->testName = "DKEFS";           // test_names.Test_name
		$this->table = 'DKEFS';              // name of database table corresponding to instrument
		// data keyed by commentID
		$this->commentID = $commentID;

		//The array of dates/timestamps to convert to database dates/timestamps
		//Any HTML_Quickform date elements must be listed here
		$this->dateTimeFields=array("Date_taken");

		//The array of selects with multiple answers allowed
		//Any HTML_Quickform multiple selects must be listed here
		$this->_selectMultipleElements = array();

		// required fields for data entry completion status
		$this->_requiredElements = array('Examiner', 'test_language');
		$this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate'); 
		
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
		if(preg_match("/DKEFS(_page[0-9]+)/",$this->page,$matches)){
			call_user_func(array($this, $matches[1]));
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
            $this->form->addElement("header", null, "Delis–Kaplan Executive Function System");
            $this->form->addElement("static", null, "</br>");

            // automatically adds examiner & date of administration
            $this->_addMetadataFields();

	}

        function _page1() {

            // display test name
            $this->form->addElement("header", null, "Delis–Kaplan Executive Function System");
            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("select", "Test_Version", "Test version", array(null=>"", "not_applicable"=>"N/A"));
            $this->form->addElement("select", "test_language", "Test language", array(null=>"", "eng"=>"eng", "fr"=>"fr"));

            $this->form->addElement("static", null, "</br>");

            $numbers = array(""=>null, '0'=>'0','1'=>'1','2'=>'2','3'=>'3','4'=>'4','5'=>'5','6'=>'6','7'=>'7','8'=>'8','9'=>'9','10'=>'10','11'=>'11','12'=>'12','13'=>'13','14'=>'14','15'=>'15','16'=>'16','17'=>'17','18'=>'18','19'=>'19','20'=>'20','21'=>'21','22'=>'22','23'=>'23','24'=>'24','25'=>'25','26'=>'26','27'=>'27','28'=>'28','29'=>'29','30'=>'30','31'=>'31','32'=>'32','33'=>'33','34'=>'34','35'=>'35','36'=>'36','37'=>'37','38'=>'38','39'=>'39','40'=>'40','41'=>'41','42'=>'42','43'=>'43','44'=>'44','45'=>'45','46'=>'46','47'=>'47','48'=>'48','49'=>'49','50'=>'50','51'=>'51','52'=>'52','53'=>'53','54'=>'54','55'=>'55','56'=>'56','57'=>'57','58'=>'58','59'=>'59','60'=>'60','61'=>'61','62'=>'62','63'=>'63','64'=>'64','65'=>'65','66'=>'66','67'=>'67','68'=>'68','69'=>'69','70'=>'70','71'=>'71','72'=>'72','73'=>'73','74'=>'74','75'=>'75','76'=>'76','77'=>'77','78'=>'78','79'=>'79','80'=>'80','81'=>'81','82'=>'82','83'=>'83','84'=>'84','85'=>'85','86'=>'86','87'=>'87','88'=>'88','89'=>'89','90'=>'90','not_applicable'=>'Not Applicable','not_answered'=>'Not Answered');

            $this->form->addElement("select", "Color_Naming_Uncorrected", "Color Naming Uncorrected", $numbers);
            $this->form->addElement("select", "Color_Naming_Self_Corrected", "Color Naming Self Corrected", $numbers);
            $this->form->addElement("select", "Color_Naming_Time", "Color Naming Time", $numbers);

            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("select", "Word_Reading_Uncorrected", "Word Reading Uncorrected", $numbers);
            $this->form->addElement("select", "Word_Reading_Self_Corrected", "Word Reading Self Corrected", $numbers);
            $this->form->addElement("select", "Word_Reading_Time", "Word Reading Time", $numbers);

            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("select", "Inhibition_Uncorrected", "Inhibition Uncorrected", $numbers);
            $this->form->addElement("select", "Inhibition_Self_Corrected", "Inhibition Self Corrected", $numbers);
            $this->form->addElement("select", "Inhibition_Time", "Inhibition Time", $numbers);

            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("select", "Switching_Uncorrected", "Switching Uncorrected", $numbers);
            $this->form->addElement("select", "Switching_Self_Corrected", "Switching Self Corrected", $numbers);
            $this->form->addElement("select", "Switching_Time", "Switching Time", $numbers);

            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("static", "Color_Naming_Scaled_Score", "Color Naming Scaled Score:");
            $this->form->addElement("static", "Word_Reading_Scaled_Score", "Word Reading Scaled Score:");
            $this->form->addElement("static", "Inhibition_Scaled_Score", "Inhibition Scaled Score:");
            $this->form->addElement("static", "Switching_Scaled_Score", "Switching Scaled Score:");

            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("static", "Color_Naming_Word_Reading_Composite_Scaled_Score", "Color Naming + Word Reading Composite Scaled Score:");

            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("static", "Inhibition_vs_Color_Naming_Contrast_Scaled_Score", "Inhibition vs Color Naming Contrast Scaled Score");
            $this->form->addElement("static", "Switching_vs_Color_Naming_Word_Reading_Contrast_Scaled_Score", "Switching vs Color Naming + Word Reading Contrast Scaled Score");
            $this->form->addElement("static", "Switching_vs_Inhibition_Contrast_Scaled_Score", "Switching vs Inhibition Contrast Scaled Score");

            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("static", "Switching_vs_Color_Naming_Contrast_Scaled_Score", "Switching vs Color Naming Contrast Scaled Score");
            $this->form->addElement("static", "Switching_vs_Word_Reading_Contrast_Scaled_Score", "Switching vs Word Reading Contrast Scaled Score");

            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("static", "Color_Naming_Total_Errors_Percentile", "Color Naming Total Errors Percentile");
            $this->form->addElement("static", "Word_Reading_Total_Errors_Percentile", "Word Reading Total Errors Percentile");
            $this->form->addElement("static", "Inhibition_Self_Corrected_Percentile", "Inhibition Self Corrected Percentile");
            $this->form->addElement("static", "Inhibition_Uncorrected_Percentile", "Inhibition Uncorrected Percentile");
            $this->form->addElement("static", "Inhibition_Total_Errors_Scaled_Score", "Inhibition Total Errors Scaled Score");
            $this->form->addElement("static", "Switching_Self_Corrected_Percentile", "Switching Self Corrected Percentile");
            $this->form->addElement("static", "Switching_Uncorrected_Percentile", "Switching Uncorrected Percentile");
            $this->form->addElement("static", "Switching_Total_Errors_Scaled_Score", "Switching Total Errors Scaled Score");

            $this->form->addElement("static", null, "</br>");

            $this->form->addElement("static", "z_score_Stroop_Condition1_scaled_score", "Z Score Condition1 Scaled Score:");
            $this->form->addElement("static", "z_score_Stroop_Condition2_scaled_score", "Z Score Condition2 Scaled Score:");
            $this->form->addElement("static", "z_score_Stroop_Condition3_scaled_score", "Z Score Condition3 Scaled Score:");
            $this->form->addElement("static", "z_score_Stroop_Condition4_scaled_score", "Z Score Condition4 Scaled Score:");

        }

        function score() {

            if ($this->_determineDataEntryCompletionStatus() == "Incomplete")
                return;

            $db =& Database::singleton();

//Color Naming Scoring

//Word Reading Scoring

//Inhibition Scoring

//Switching Scoring


            $Stroop_Condition1_scaled_score = $db->pselectOne("SELECT Stroop_Condition1_scaled_score FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $z_score_Stroop_Condition1_scaled_score = ($Stroop_Condition1_scaled_score - 10.0) / 3.0;

            $Stroop_Condition2_scaled_score = $db->pselectOne("SELECT Stroop_Condition2_scaled_score FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $z_score_Stroop_Condition2_scaled_score = ($Stroop_Condition2_scaled_score - 10.0) / 3.0;

            $Stroop_Condition3_scaled_score = $db->pselectOne("SELECT Stroop_Condition3_scaled_score FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $z_score_Stroop_Condition3_scaled_score = ($Stroop_Condition3_scaled_score - 10.0) / 3.0;

            $Stroop_Condition4_scaled_score = $db->pselectOne("SELECT Stroop_Condition4_scaled_score FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $z_score_Stroop_Condition4_scaled_score = ($Stroop_Condition4_scaled_score - 10.0) / 3.0;

            $set = array("z_score_Stroop_Condition1_scaled_score"=>$z_score_Stroop_Condition1_scaled_score, "z_score_Stroop_Condition2_scaled_score"=>$z_score_Stroop_Condition2_scaled_score, "z_score_Stroop_Condition3_scaled_score"=>$z_score_Stroop_Condition3_scaled_score, "z_score_Stroop_Condition4_scaled_score"=>$z_score_Stroop_Condition4_scaled_score);

            if (!empty($this->commentID)) {
                $db->update($this->table, $set, array("CommentID"=>$this->commentID));
            }

        }

        function nextPage()
        {
                $db =& Database::singleton();
                $record = $db->pselect("SELECT subtest_name from instrument_subtests where test_name like '%$this->testName%'", array());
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
