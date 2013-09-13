<?php
class NDB_BVL_Instrument_navigational_task_session_2 extends NDB_BVL_Instrument
{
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
        $this->testName = "navigational_task_session_2";           // test_names.Test_name
        $this->table = 'navigational_task_session_2';              // name of database table corresponding to instrument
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
            case "navigational_task_session_2_page1":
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
        $this->form->addElement('header', 'instrument_title', "Navigational Task Session 2");
        
        // automatically adds examiner & date of administration
        $this->_addMetadataFields();
    }
   
    function _page1(){
        
       //add form Elements here as needed.
       //continue onto further pages, if needed.

		$this->form->addElement('header', 'instrument_title', "Navigational Task Session 2");

        	$this->form->addElement("static", null, "</br>");

		$this->form->addElement('header', null, "Unreal Tests Variables of Interest");

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Go/No-Go</b>");

		$this->form->addElement("static", "GoNoGo_TTC", "Number of trials to criteria" . $this->indent);
		$this->form->addElement("static", "GoNoGo_CriteriaReached", "Whether participant has reached criteria" . $this->indent);
		$this->form->addElement("static", "GoNoGo_Probe1_PctCorrect", "Percent correct on probe 1" . $this->indent);
		$this->form->addElement("static", "GoNoGo_Probe1and2_PctCorrect", "Percent correct on all probes" . $this->indent);
		$this->form->addElement("static", "GoNoGo_AllOpen1_PctCorrect", "Percent correct on All Open 1" . $this->indent);
		$this->form->addElement("static", "GoNoGo_AllOpen2_PctCorrect", "Percent correct on All Open 2" . $this->indent);

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Pairs</b>");

		$this->form->addElement("static", "Pairs_TTC", "Trials to Criteria" . $this->indent);
		$this->form->addElement("static", "Pairs_TrialsAdministered", "Number of trials administered" . $this->indent);
		$this->form->addElement("static", "Pairs_CriteriaReached", "Whether participant has reached criteria" . $this->indent);
		$this->form->addElement("static", "Pairs_Probe1_PctCorrect", "Percent correct on Probe1" . $this->indent);
		$this->form->addElement("static", "Pairs_Probe1and2_PctCorrect", "Percent correct on all probes" . $this->indent);
		$this->form->addElement("static", "Pairs_AllOpen1_PctCorrect", "Percent correct on All Open 1" . $this->indent);
		$this->form->addElement("static", "Pairs_AverageLatency", "Average latency of learning trials" . $this->indent);

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Wayfinding</b>");

		$this->form->addElement("static", "WF_MeanPctAccuracy", "Mean percent accuracy" . $this->indent);
		$this->form->addElement("static", "WF_MeanPctAccuracy3xIdealTime", "Mean percent accuracy 3x ideal time" . $this->indent);
		$this->form->addElement("static", "WF_MeanPctDistanceError", "Mean percent distance error" . $this->indent);
		$this->form->addElement("static", "WF_MeanPctTimeError", "Mean percent time error" . $this->indent);

        	$this->form->addElement("static", null, "</br>");

		$this->form->addElement('header', null, "Control Variables");

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Rey Osterrieth (RO)</b>");

        	$this->form->addElement("static", "ROCopy", "RO Copy" . $this->indent);
        	$this->form->addElement("static", "ROImmediateRecall", "Immediate Recall" . $this->indent);
        	$this->form->addElement("static", "RODelayRecall", "Delay Recall" . $this->indent);

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Rey Auditory Verbal Learning Test (RAVLT)</b>");

		$this->form->addElement("static", "RAVLTTotalRecall", "Total Recall" . $this->indent);
		$this->form->addElement("static", "RAVLTListBRecall", "List B Recall" . $this->indent);
		$this->form->addElement("static", "RAVLTInterferenceRecall", "Interference Recall" . $this->indent);
		$this->form->addElement("static", "MinuteDelayRecall", "Minute Delay Recall" . $this->indent);
		$this->form->addElement("static", "RAVLT30", "RAVLT 30" . $this->indent);
		$this->form->addElement("static", "RAVLTRecognitionListA", "Recognition List A" . $this->indent);
		$this->form->addElement("static", "RAVLTRecognitionListB", "Recognition List B" . $this->indent);
		$this->form->addElement("static", "RAVLTMisattributions", "Misattributions" . $this->indent);
		$this->form->addElement("static", "RAVLTFalsePositives", "False Positives" . $this->indent);

        	$this->form->addElement("static", null, "</br>");
		$this->form->addElement('static', null, "<b>Other test scores</b>");

		$this->form->addElement("static", "PerceivedStressScore", "Perceived Stress Score" . $this->indent);
		$this->form->addElement("static", "QualityofLifeScore", "Quality of Life Score" . $this->indent);
		$this->form->addElement("static", "SelfEsteemQuestionnaireScore", "Self Esteem Questionnaire Score" . $this->indent);
		$this->form->addElement("static", "SantaBarbaraSenseofDirectionScaleScore", "Santa Barbara Sense of Direction Scale Score" . $this->indent);
		$this->form->addElement("static", "BarrattImpulsivityScaleScore", "Barratt Impulsivity Scale Score" . $this->indent);

    }
   
}
?>
