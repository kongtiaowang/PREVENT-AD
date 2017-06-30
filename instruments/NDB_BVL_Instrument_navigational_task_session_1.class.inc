<?php
class NDB_BVL_Instrument_navigational_task_session_1 extends NDB_BVL_Instrument
{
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
        $this->testName = "navigational_task_session_1";           // test_names.Test_name
        $this->table = 'navigational_task_session_1';              // name of database table corresponding to instrument
        // data keyed by commentID
        $this->commentID = $commentID;
        
        //The array of dates/timestamps to convert to database dates/timestamps
        //Any HTML_Quickform date elements must be listed here
        $this->dateTimeFields=array("Date_taken");
            
        //The array of selects with multiple answers allowed
        //Any HTML_Quickform multiple selects must be listed here
        $this->_selectMultipleElements = array();

        // required fields for data entry completion status
        $this->_requiredElements = array('Examiner',);

        // setup the form
        $this->_setupForm();

    }
    
    //If the instrument is not paged, remove the switch from the _setupForm method and add all the form Elements in this function.
    
    /**
    * method to build the HTML_Quickform object into a paged form
    *
    * @return void
    * @access private
    */
    function _setupForm(){
        switch($this->page) {
            case "navigational_task_session_1_page1":
            $this->_page1();
            break;
            
            default:
            $this->_main();
            break;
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
        $this->form->addElement('header', 'instrument_title', "Navigational Task Session 1");
        
        // automatically adds examiner & date of administration
        $this->_addMetadataFields();
    }
   
    function _page1(){
        
       //add form Elements here as needed.
       //continue onto further pages, if needed.

		$this->form->addElement('header', 'instrument_title', "Navigational Task Session 1");

        	$this->form->addElement("static", null, "</br>");

		$this->form->addElement("static", "TestedBeforeMedicationGiven", "Tested Before Medication Given" . $this->indent);

		$this->form->addElement('header', null, "Unreal Tests Variables of Interest");

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>4 on 8</b>");

		$this->form->addElement("static", "VM_4on8_TTC", "Trials to criteria: Number of trials required to reach criteria (no errors on part 2 of a trial)" . $this->indent);
		$this->form->addElement("static", "VM_4on8_2GroupsStrategy", "Two group strategy" . $this->indent);
		$this->form->addElement("static", "VM_4on8_4GroupsStrategy", "4 group strategy" . $this->indent);
		$this->form->addElement("static", "VM_4on8_AbsoluteProbeErrors", "Errors on the probe made in absolute space" . $this->indent);
		$this->form->addElement("static", "VM_4on8_RotationalProbeErrors", "Errors on the probe after rotation" . $this->indent);
		$this->form->addElement("static", "VM_4on8_CriteriaReached", "Whether participant has reached criteria" . $this->indent);

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>4/8 Errors</b>");

		$this->form->addElement("static", "VM_4on8_ErrorsPart2ofABA", "First three trials (A B A)" . $this->indent);
		$this->form->addElement("static", "VM_4on8_AveragePart2ErrorsNoProbe", "Average errors for all A and B type trials, not including part 2 of the probe" . $this->indent);
		$this->form->addElement("static", "VM_4on8_AveragePart2ErrorsAtrials", "Average Part 2 Errors A trials" . $this->indent);
		$this->form->addElement("static", "VM_4on8_ErrorsAminusB", "Errors on First trial minus errors on second trial (A - B)" . $this->indent);
		$this->form->addElement("static", "VM_4on8_ErrorsPart2ofTrial1", "Errors Part 2 of Trial 1" . $this->indent);
		$this->form->addElement("static", "VM_4on8_ErrorsPart2ofTrial2", "Errors Part 2 of Trial 2" . $this->indent);
		$this->form->addElement("static", "VM_4on8_ErrorsPart2ofTrial3", "Errors Part 2 of Trial 3" . $this->indent);
		$this->form->addElement("static", "VM_4on8_TotalErrors", "Part 1 and part 2 of all trials except for probe errors" . $this->indent);
		$this->form->addElement("static", "VM_4on8_AverageErrors", "VM_4on8_TotalErrors divided by the number of trials completed (excluding the probe)" . $this->indent);

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Latency</b>");

		$this->form->addElement("static", "VM_4on8_LatencyofABA", "Latency of first three trials (A B A)" . $this->indent);
		$this->form->addElement("static", "VM_4on8_TotalLatency", "Total Latency" . $this->indent);
		$this->form->addElement("static", "VM_4on8_LatencyTrial1", "Latency Trial 1" . $this->indent);
		$this->form->addElement("static", "VM_4on8_LatencyTrial2", "Latency Trial 2" . $this->indent);
		$this->form->addElement("static", "VM_4on8_LatencyTrial3", "Latency Trial 3" . $this->indent);
		$this->form->addElement("static", "VM_4on8_AverageLatency", "Total latency divided by the number of trials excluding the probe" . $this->indent);
		$this->form->addElement("static", "VM_4on8_AverageLatencyPart2", "Total latency on part 2 divided by the number of trials excluding the probe" . $this->indent);
        
        	$this->form->addElement("static", null, "</br>");

		$this->form->addElement('header', null, "Control Variables");

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Stroop</b>");

		$this->form->addElement("static", "StroopCard1time", "Stroop Card 1 time" . $this->indent);
		$this->form->addElement("static", "StroopCard1errors", "Stroop Card 1 errors" . $this->indent);
		$this->form->addElement("static", "StroopCard2time", "Stroop Card 2 time" . $this->indent);
		$this->form->addElement("static", "StroopCard2errors", "Stroop Card 2 errors" . $this->indent);
		$this->form->addElement("static", "StroopCard3time", "Stroop Card 3 time" . $this->indent);
		$this->form->addElement("static", "StroopCard3errors", "Stroop Card 3 errors" . $this->indent);
		$this->form->addElement("static", "StroopInterference", "Card3 time minus Card1 time" . $this->indent);

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Trails</b>");

		$this->form->addElement("static", "TrailsPartAtime", "Trails Part A time" . $this->indent);
		$this->form->addElement("static", "TrailsPartAerrors", "Trails Part A errors" . $this->indent);
		$this->form->addElement("static", "TrailsPartBtime", "Trails Part B time" . $this->indent);
		$this->form->addElement("static", "TrailsPartBerrors", "Trails Part B errors" . $this->indent);

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Other test scores</b>");

		$this->form->addElement("static", "MocaScore", "Moca Score" . $this->indent);
		$this->form->addElement("static", "GDSscore", "GDS score" . $this->indent);
		$this->form->addElement("static", "TONI_IQ", "TONI IQ" . $this->indent);
		$this->form->addElement("static", "DigitSymbolScore", "Digit Symbol Score" . $this->indent);


    }
   
}
?>
