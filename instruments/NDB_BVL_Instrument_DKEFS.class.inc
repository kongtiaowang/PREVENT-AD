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

            $numbers = array(""=>null, '-20'=>'-20', '-19'=>'-19', '-18'=>'-18', '-17'=>'-17', '-16'=>'-16', '-15'=>'-15', '-14'=>'-14', '-13'=>'-13', '-12'=>'-12', '-11'=>'-11', '-10'=>'-10', '-9'=>'-9', '-8'=>'-8', '-7'=>'-7', '-6'=>'-6', '-5'=>'-5', '-4'=>'-4', '-3'=>'-3', '-2'=>'-2', '-1'=>'-1', '0'=>'0','1'=>'1','2'=>'2','3'=>'3','4'=>'4','5'=>'5','6'=>'6','7'=>'7','8'=>'8','9'=>'9','10'=>'10','11'=>'11','12'=>'12','13'=>'13','14'=>'14','15'=>'15','16'=>'16','17'=>'17','18'=>'18','19'=>'19','20'=>'20','21'=>'21','22'=>'22','23'=>'23','24'=>'24','25'=>'25','26'=>'26','27'=>'27','28'=>'28','29'=>'29','30'=>'30','31'=>'31','32'=>'32','33'=>'33','34'=>'34','35'=>'35','36'=>'36','37'=>'37','38'=>'38','39'=>'39','40'=>'40','41'=>'41','42'=>'42','43'=>'43','44'=>'44','45'=>'45','46'=>'46','47'=>'47','48'=>'48','49'=>'49','50'=>'50','51'=>'51','52'=>'52','53'=>'53','54'=>'54','55'=>'55','56'=>'56','57'=>'57','58'=>'58','59'=>'59','60'=>'60','61'=>'61','62'=>'62','63'=>'63','64'=>'64','65'=>'65','66'=>'66','67'=>'67','68'=>'68','69'=>'69','70'=>'70','71'=>'71','72'=>'72','73'=>'73','74'=>'74','75'=>'75','76'=>'76','77'=>'77','78'=>'78','79'=>'79','80'=>'80','81'=>'81','82'=>'82','83'=>'83','84'=>'84','85'=>'85','86'=>'86','87'=>'87','88'=>'88','89'=>'89','90'=>'90','91'=>'91','92'=>'92','93'=>'93','94'=>'94','95'=>'95','96'=>'96','97'=>'97','98'=>'98','99'=>'99','100'=>'100','101'=>'101','102'=>'102','103'=>'103','104'=>'104','105'=>'105','106'=>'106','107'=>'107','108'=>'108','109'=>'109','110'=>'110','111'=>'111','112'=>'112','113'=>'113','114'=>'114','115'=>'115','116'=>'116','117'=>'117','118'=>'118','119'=>'119','120'=>'120','121'=>'121','122'=>'122','123'=>'123','124'=>'124','125'=>'125','126'=>'126','127'=>'127','128'=>'128','129'=>'129','130'=>'130','131'=>'131','132'=>'132','133'=>'133','134'=>'134','135'=>'135','136'=>'136','137'=>'137','138'=>'138','139'=>'139','140'=>'140','141'=>'141','142'=>'142','143'=>'143','144'=>'144','145'=>'145','146'=>'146','147'=>'147','148'=>'148','149'=>'149','150'=>'150','151'=>'151','152'=>'152','153'=>'153','154'=>'154','155'=>'155','156'=>'156','157'=>'157','158'=>'158','159'=>'159','160'=>'160','161'=>'161','162'=>'162','163'=>'163','164'=>'164','165'=>'165','166'=>'166','167'=>'167','168'=>'168','169'=>'169','170'=>'170','171'=>'171','172'=>'172','173'=>'173','174'=>'174','175'=>'175','176'=>'176','177'=>'177','178'=>'178','179'=>'179','180'=>'180','181'=>'181','182'=>'182','183'=>'183','184'=>'184','185'=>'185','186'=>'186','187'=>'187','188'=>'188','189'=>'189','190'=>'190','191'=>'191','192'=>'192','193'=>'193','194'=>'194','195'=>'195','196'=>'196','197'=>'197','198'=>'198','199'=>'199','200'=>'200','not_applicable'=>'Not Applicable','not_answered'=>'Not Answered');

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

            $this->form->addElement("static", "z_score_Color_Naming_Scaled_Score", "Z Score Color Naming Scaled Score:");
            $this->form->addElement("static", "z_score_Word_Reading_Scaled_Score", "Z Score Word Reading Scaled Score:");
            $this->form->addElement("static", "z_score_Inhibition_Scaled_Score", "Z Score Inhibition Scaled Score:");
            $this->form->addElement("static", "z_score_Switching_Scaled_Score", "Z Score Switching Scaled Score:");

        }

        function score() {

            if ($this->_determineDataEntryCompletionStatus() == "Incomplete")
                return;

            $db =& Database::singleton();

            $query_candidate_age = $db->pselectOne("select Candidate_Age from DKEFS where CommentId=:cid", array('cid'=>$this->commentID));
            if (!empty($query_candidate_age)) {
                $this->candidate_age = floor(($query_candidate_age)/12);
            }
            if ($this->candidate_age >= 16 && $this->candidate_age <= 19) {
                $age = 16;
            } elseif($this->candidate_age >= 20 && $this->candidate_age <= 29) {
                $age = 20;
            } elseif($this->candidate_age >= 30 && $this->candidate_age <= 39) {
                $age = 30;
            } elseif($this->candidate_age >= 40 && $this->candidate_age <= 49) {
                $age = 40;
            } elseif($this->candidate_age >= 50 && $this->candidate_age <= 59) {
                $age = 50;
            } elseif($this->candidate_age >= 60 && $this->candidate_age <= 69) {
                $age = 60;
            } elseif($this->candidate_age >= 70 && $this->candidate_age <= 79) {
                $age = 70;
            } elseif($this->candidate_age >= 80 && $this->candidate_age <= 89) {
                $age = 80;
            } else {
                $age = 16;
            }



//Color Naming Scoring
            $Color_Naming_Time = $db->pselectOne("SELECT Color_Naming_Time FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
if ($age == 16) {
 if ($Color_Naming_Time > 46) {
  $Color_Naming_Time = 47;
 } elseif ($Color_Naming_Time < 10) {
  $Color_Naming_Time = 9;
 }
} elseif ($age == 20) {
 if ($Color_Naming_Time > 46) {
  $Color_Naming_Time = 47;
 } elseif ($Color_Naming_Time < 10) {
  $Color_Naming_Time = 9;
 }
} elseif ($age == 30) {
 if ($Color_Naming_Time > 46) {
  $Color_Naming_Time = 47;
 } elseif ($Color_Naming_Time < 10) {
  $Color_Naming_Time = 9;
 }
} elseif ($age == 40) {
 if ($Color_Naming_Time > 48) {
  $Color_Naming_Time = 47;
 } elseif ($Color_Naming_Time < 11) {
  $Color_Naming_Time = 10;
 }
} elseif ($age == 50) {
 if ($Color_Naming_Time > 49) {
  $Color_Naming_Time = 50;
 } elseif ($Color_Naming_Time < 11) {
  $Color_Naming_Time = 10;
 }
} elseif ($age == 60) {
 if ($Color_Naming_Time > 52) {
  $Color_Naming_Time = 53;
 } elseif ($Color_Naming_Time < 13) {
  $Color_Naming_Time = 12;
 }
} elseif ($age == 70) {
 if ($Color_Naming_Time > 54) {
  $Color_Naming_Time = 55;
 } elseif ($Color_Naming_Time < 14) {
  $Color_Naming_Time = 13;
 }
} elseif ($age == 80) {
 if ($Color_Naming_Time > 58) {
  $Color_Naming_Time = 59;
 } elseif ($Color_Naming_Time < 15) {
  $Color_Naming_Time = 14;
 }
}
            $Color_Naming_Scaled_Score = $db->pselectOne("SELECT scaled_score FROM DKEFS_Color_Naming WHERE age=:age AND raw_score=:raw_score", array("age"=>$age, "raw_score"=>$Color_Naming_Time));
if (!empty($Color_Naming_Scaled_Score)) {
            $z_score_Color_Naming_Scaled_Score = ($Color_Naming_Scaled_Score - 10.0) / 3.0;
}
//Word Reading Scoring
            $Word_Reading_Time = $db->pselectOne("SELECT Word_Reading_Time FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
if ($age == 16) {
 if ($Word_Reading_Time > 36) {
  $Word_Reading_Time = 37;
 } elseif ($Word_Reading_Time < 7) {
  $Word_Reading_Time = 6;
 }
} elseif ($age == 20) {
 if ($Word_Reading_Time > 36) {
  $Word_Reading_Time = 37;
 } elseif ($Word_Reading_Time < 7) {
  $Word_Reading_Time = 6;
 }
} elseif ($age == 30) {
 if ($Word_Reading_Time > 36) {
  $Word_Reading_Time = 37;
 } elseif ($Word_Reading_Time < 7) {
  $Word_Reading_Time = 6;
 }
} elseif ($age == 40) {
 if ($Word_Reading_Time > 36) {
  $Word_Reading_Time = 37;
 } elseif ($Word_Reading_Time < 7) {
  $Word_Reading_Time = 6;
 }
} elseif ($age == 50) {
 if ($Word_Reading_Time > 37) {
  $Word_Reading_Time = 38;
 } elseif ($Word_Reading_Time < 7) {
  $Word_Reading_Time = 6;
 }
} elseif ($age == 60) {
 if ($Word_Reading_Time > 41) {
  $Word_Reading_Time = 42;
 } elseif ($Word_Reading_Time < 7) {
  $Word_Reading_Time = 6;
 }
} elseif ($age == 70) {
 if ($Word_Reading_Time > 42) {
  $Word_Reading_Time = 43;
 } elseif ($Word_Reading_Time < 9) {
  $Word_Reading_Time = 8;
 }
} elseif ($age == 80) {
 if ($Word_Reading_Time > 43) {
  $Word_Reading_Time = 44;
 } elseif ($Word_Reading_Time < 10) {
  $Word_Reading_Time = 9;
 }
}
            $Word_Reading_Scaled_Score = $db->pselectOne("SELECT scaled_score FROM DKEFS_Word_Reading WHERE age=:age AND raw_score=:raw_score", array("age"=>$age, "raw_score"=>$Word_Reading_Time));
if (!empty($Word_Reading_Scaled_Score)) {
            $z_score_Word_Reading_Scaled_Score = ($Word_Reading_Scaled_Score - 10.0) / 3.0;
}
//Inhibition Scoring
            $Inhibition_Time = $db->pselectOne("SELECT Inhibition_Time FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
if ($age == 16) {
 if ($Inhibition_Time > 88) {
  $Inhibition_Time = 89;
 } elseif ($Inhibition_Time < 14) {
  $Inhibition_Time = 13;
 }
} elseif ($age == 20) {
 if ($Inhibition_Time > 84) {
  $Inhibition_Time = 85;
 } elseif ($Inhibition_Time < 14) {
  $Inhibition_Time = 13;
 }
} elseif ($age == 30) {
 if ($Inhibition_Time > 87) {
  $Inhibition_Time = 88;
 } elseif ($Inhibition_Time < 19) {
  $Inhibition_Time = 18;
 }
} elseif ($age == 40) {
 if ($Inhibition_Time > 92) {
  $Inhibition_Time = 93;
 } elseif ($Inhibition_Time < 19) {
  $Inhibition_Time = 18;
 }
} elseif ($age == 50) {
 if ($Inhibition_Time > 104) {
  $Inhibition_Time = 105;
 } elseif ($Inhibition_Time < 19) {
  $Inhibition_Time = 18;
 }
} elseif ($age == 60) {
 if ($Inhibition_Time > 118) {
  $Inhibition_Time = 119;
 } elseif ($Inhibition_Time < 21) {
  $Inhibition_Time = 20;
 }
} elseif ($age == 70) {
 if ($Inhibition_Time > 127) {
  $Inhibition_Time = 128;
 } elseif ($Inhibition_Time < 22) {
  $Inhibition_Time = 21;
 }
} elseif ($age == 80) {
 if ($Inhibition_Time > 163) {
  $Inhibition_Time = 164;
 } elseif ($Inhibition_Time < 22) {
  $Inhibition_Time = 21;
 }
}
            $Inhibition_Scaled_Score = $db->pselectOne("SELECT scaled_score FROM DKEFS_Inhibition WHERE age=:age AND raw_score=:raw_score", array("age"=>$age, "raw_score"=>$Inhibition_Time));
if (!empty($Inhibition_Scaled_Score)) {
            $z_score_Inhibition_Scaled_Score = ($Inhibition_Scaled_Score - 10.0) / 3.0;
}
//Switching Scoring
            $Switching_Time = $db->pselectOne("SELECT Switching_Time FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
if ($age == 16) {
 if ($Switching_Time > 99) {
  $Switching_Time = 100;
 } elseif ($Switching_Time < 18) {
  $Switching_Time = 17;
 }
} elseif ($age == 20) {
 if ($Switching_Time > 93) {
  $Switching_Time = 94;
 } elseif ($Switching_Time < 17) {
  $Switching_Time = 16;
 }
} elseif ($age == 30) {
 if ($Switching_Time > 97) {
  $Switching_Time = 98;
 } elseif ($Switching_Time < 18) {
  $Switching_Time = 17;
 }
} elseif ($age == 40) {
 if ($Switching_Time > 111) {
  $Switching_Time = 112;
 } elseif ($Switching_Time < 20) {
  $Switching_Time = 19;
 }
} elseif ($age == 50) {
 if ($Switching_Time > 129) {
  $Switching_Time = 130;
 } elseif ($Switching_Time < 21) {
  $Switching_Time = 20;
 }
} elseif ($age == 60) {
 if ($Switching_Time > 137) {
  $Switching_Time = 138;
 } elseif ($Switching_Time < 22) {
  $Switching_Time = 21;
 }
} elseif ($age == 70) {
 if ($Switching_Time > 142) {
  $Switching_Time = 143;
 } elseif ($Switching_Time < 23) {
  $Switching_Time = 22;
 }
} elseif ($age == 80) {
 if ($Switching_Time > 170) {
  $Switching_Time = 171;
 } elseif ($Switching_Time < 29) {
  $Switching_Time = 28;
 }
}
            $Switching_Scaled_Score = $db->pselectOne("SELECT scaled_score FROM DKEFS_Switching WHERE age=:age AND raw_score=:raw_score", array("age"=>$age, "raw_score"=>$Switching_Time));
if (!empty($Switching_Scaled_Score)) {
            $z_score_Switching_Scaled_Score = ($Switching_Scaled_Score - 10.0) / 3.0;
}
//color naming word reading
if (!empty($Color_Naming_Scaled_Score) && !empty($Word_Reading_Scaled_Score)) {
            $sum_color_naming_word_reading = $Color_Naming_Scaled_Score + $Word_Reading_Scaled_Score;
}
if ($sum_color_naming_word_reading > 36) {
    $sum_color_naming_word_reading = 37;
}
            $Color_Naming_Word_Reading_Composite_Scaled_Score = $db->pselectOne("SELECT scaled_score FROM DKEFS_Color_Naming_Word_Reading WHERE raw_score=:raw_score", array("raw_score"=>$sum_color_naming_word_reading));

//inhibition vs color naming contrast
if (!empty($Inhibition_Scaled_Score) && !empty($Color_Naming_Scaled_Score)) {
            $diff_inhibition_color_naming = $Inhibition_Scaled_Score - $Color_Naming_Scaled_Score;
}
if ($diff_inhibition_color_naming < -8) {
 $diff_inhibition_color_naming = -9;
} elseif ($diff_inhibition_color_naming > 8) {
 $diff_inhibition_color_naming = 9;
}
            $Inhibition_vs_Color_Naming_Contrast_Scaled_Score = $db->pselectOne("SELECT scaled_score FROM DKEFS_Inhibition_vs_Color_Naming WHERE raw_score=:raw_score", array("raw_score"=>$diff_inhibition_color_naming));

//switching vs color naming word reading contrast
if (!empty($Switching_Scaled_Score) && !empty($sum_color_naming_word_reading)) {
            $diff_switching_color_naming_word_reading = $Switching_Scaled_Score - $sum_color_naming_word_reading;
}
if ($diff_switching_color_naming_word_reading < -8) {
 $diff_switching_color_naming_word_reading = -9;
} elseif ($diff_switching_color_naming_word_reading > 8) {
 $diff_switching_color_naming_word_reading = 9;
}
            $Switching_vs_Color_Naming_Word_Reading_Contrast_Scaled_Score = $db->pselectOne("SELECT scaled_score FROM DKEFS_Switching_vs_Color_Naming_Word_Reading WHERE raw_score=:raw_score", array("raw_score"=>$diff_switching_color_naming_word_reading));

//switching vs inhibition contrast
if (!empty($Switching_Scaled_Score) && !empty($Inhibition_Scaled_Score)) {
            $diff_switching_inhibition = $Switching_Scaled_Score - $Inhibition_Scaled_Score;
}
if ($diff_switching_inhibition < -7) {
 $diff_switching_inhibition = -8;
} elseif ($diff_switching_inhibition > 7) {
 $diff_switching_inhibition = 8;
}
            $Switching_vs_Inhibition_Contrast_Scaled_Score = $db->pselectOne("SELECT scaled_score FROM DKEFS_Switching_vs_Inhibition WHERE raw_score=:raw_score", array("raw_score"=>$diff_switching_inhibition));

//switching vs color naming contrast
if (!empty($Switching_Scaled_Score) && !empty($Color_Naming_Scaled_Score)) {
            $diff_switching_color_naming = $Switching_Scaled_Score - $Color_Naming_Scaled_Score;
}
if ($diff_switching_color_naming < -9) {
 $diff_switching_color_naming = -10;
} elseif ($diff_switching_color_naming > 9) {
 $diff_switching_color_naming = 10;
}
            $Switching_vs_Color_Naming_Contrast_Scaled_Score = $db->pselectOne("SELECT scaled_score FROM DKEFS_Switching_vs_Color_Naming WHERE raw_score=:raw_score", array("raw_score"=>$diff_switching_color_naming));

//switching vs word reading contrast
if (!empty($Switching_Scaled_Score) && !empty($Word_Reading_Scaled_Score)) {
            $diff_switching_word_reading = $Switching_Scaled_Score - $Word_Reading_Scaled_Score;
}
if ($diff_switching_word_reading < -8) {
 $diff_switching_word_reading = -9;
} elseif ($diff_switching_word_reading > 8) {
 $diff_switching_word_reading = 9;
}
            $Switching_vs_Word_Reading_Contrast_Scaled_Score = $db->pselectOne("SELECT scaled_score FROM DKEFS_Switching_vs_Word_Reading WHERE raw_score=:raw_score", array("raw_score"=>$diff_switching_word_reading));

//color naming total errors percentile
            $Color_Naming_Self_Corrected = $db->pselectOne("SELECT Color_Naming_Self_Corrected FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $Color_Naming_Uncorrected = $db->pselectOne("SELECT Color_Naming_Uncorrected FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
if (!empty($Color_Naming_Self_Corrected) && !empty($Color_Naming_Uncorrected)) {
            $total_color_naming_errors = $Color_Naming_Self_Corrected + $Color_Naming_Uncorrected;
}
if ($age == 16) {
 if () {

 } elseif () {

 }
} elseif ($age == 20) {
 if () {

 } elseif () {

 }
} elseif ($age == 30) {
 if () {

 } elseif () {

 }
} elseif ($age == 40) {
 if () {

 } elseif () {

 }
} elseif ($age == 50) {
 if () {

 } elseif () {

 }
} elseif ($age == 60) {
 if () {

 } elseif () {

 }
} elseif ($age == 70) {
 if () {

 } elseif () {

 }
} elseif ($age == 80) {
 if () {

 } elseif () {

 }
}
            $Color_Naming_Total_Errors_Percentile = $db->pselectOne("SELECT percentile FROM DKEFS_Color_Naming_Total_Errors_Percentile WHERE raw_score=:raw_score", array("raw_score"=>$total_color_naming_errors));

//word reading total errors percentile
            $Word_Reading_Self_Corrected = $db->pselectOne("SELECT Word_Reading_Self_Corrected FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
            $Word_Reading_Uncorrected = $db->pselectOne("SELECT Word_Reading_Uncorrected FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
if (!empty($Word_Reading_Self_Corrected) && !empty($Word_Reading_Uncorrected)) {
            $total_word_reading_errors = $Word_Reading_Self_Corrected + $Word_Reading_Uncorrected;
}
if ($age == 16) {
 if () {

 } elseif () {

 }
} elseif ($age == 20) {
 if () {

 } elseif () {

 }
} elseif ($age == 30) {
 if () {

 } elseif () {

 }
} elseif ($age == 40) {
 if () {

 } elseif () {

 }
} elseif ($age == 50) {
 if () {

 } elseif () {

 }
} elseif ($age == 60) {
 if () {

 } elseif () {

 }
} elseif ($age == 70) {
 if () {

 } elseif () {

 }
} elseif ($age == 80) {
 if () {

 } elseif () {

 }
}
            $Word_Reading_Total_Errors_Percentile = $db->pselectOne("SELECT percentile FROM DKEFS_Word_Reading_Total_Errors_Percentile WHERE raw_score=:raw_score", array("raw_score"=>$total_word_reading_errors));

//inhibition corrected percentile
            $Inhibition_Self_Corrected = $db->pselectOne("SELECT Inhibition_Self_Corrected FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
if ($age == 16) {
 if () {

 } elseif () {

 }
} elseif ($age == 20) {
 if () {

 } elseif () {

 }
} elseif ($age == 30) {
 if () {

 } elseif () {

 }
} elseif ($age == 40) {
 if () {

 } elseif () {

 }
} elseif ($age == 50) {
 if () {

 } elseif () {

 }
} elseif ($age == 60) {
 if () {

 } elseif () {

 }
} elseif ($age == 70) {
 if () {

 } elseif () {

 }
} elseif ($age == 80) {
 if () {

 } elseif () {

 }
}
            $Inhibition_Self_Corrected_Percentile = $db->pselectOne("SELECT percentile FROM DKEFS_Inhibition_Total_Corrected_Errors_Percentile WHERE raw_score=:raw_score", array("raw_score"=>$Inhibition_Self_Corrected));
//inhibition uncorrected percentile
            $Inhibition_Uncorrected = $db->pselectOne("SELECT Inhibition_Uncorrected FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
if ($age == 16) {
 if () {

 } elseif () {

 }
} elseif ($age == 20) {
 if () {

 } elseif () {

 }
} elseif ($age == 30) {
 if () {

 } elseif () {

 }
} elseif ($age == 40) {
 if () {

 } elseif () {

 }
} elseif ($age == 50) {
 if () {

 } elseif () {

 }
} elseif ($age == 60) {
 if () {

 } elseif () {

 }
} elseif ($age == 70) {
 if () {

 } elseif () {

 }
} elseif ($age == 80) {
 if () {

 } elseif () {

 }
}
            $Inhibition_Uncorrected_Percentile = $db->pselectOne("SELECT percentile FROM DKEFS_Inhibition_Total_Uncorrected_Errors_Percentile WHERE raw_score=:raw_score", array("raw_score"=>$Inhibition_Uncorrected));
//inhibition total errors scaled score
if (!empty($Inhibition_Self_Corrected) && !empty($Inhibition_Uncorrected)) {
            $total_inhibition_errors = $Inhibition_Self_Corrected + $Inhibition_Uncorrected;
}
if ($age == 16) {
 if () {

 } elseif () {

 }
} elseif ($age == 20) {
 if () {

 } elseif () {

 }
} elseif ($age == 30) {
 if () {

 } elseif () {

 }
} elseif ($age == 40) {
 if () {

 } elseif () {

 }
} elseif ($age == 50) {
 if () {

 } elseif () {

 }
} elseif ($age == 60) {
 if () {

 } elseif () {

 }
} elseif ($age == 70) {
 if () {

 } elseif () {

 }
} elseif ($age == 80) {
 if () {

 } elseif () {

 }
}
            $Inhibition_Total_Errors_Scaled_Score = $db->pselectOne("SELECT percentile FROM DKEFS_Inhibition_Total_Errors WHERE raw_score=:raw_score", array("raw_score"=>$total_inhibition_errors));

//switching corrected percentile
            $Switching_Self_Corrected = $db->pselectOne("SELECT Switching_Self_Corrected FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
if ($age == 16) {
 if () {

 } elseif () {

 }
} elseif ($age == 20) {
 if () {

 } elseif () {

 }
} elseif ($age == 30) {
 if () {

 } elseif () {

 }
} elseif ($age == 40) {
 if () {

 } elseif () {

 }
} elseif ($age == 50) {
 if () {

 } elseif () {

 }
} elseif ($age == 60) {
 if () {

 } elseif () {

 }
} elseif ($age == 70) {
 if () {

 } elseif () {

 }
} elseif ($age == 80) {
 if () {

 } elseif () {

 }
}
            $Switching_Self_Corrected_Percentile = $db->pselectOne("SELECT percentile FROM DKEFS_Switching_Total_Corrected_Errors_Percentile WHERE raw_score=:raw_score", array("raw_score"=>$Switching_Self_Corrected));
//switching uncorrected percentile
            $Switching_Uncorrected = $db->pselectOne("SELECT Switching_Uncorrected FROM DKEFS WHERE CommentID=:cid", array("cid"=>$this->commentID));
if ($age == 16) {
 if () {

 } elseif () {

 }
} elseif ($age == 20) {
 if () {

 } elseif () {

 }
} elseif ($age == 30) {
 if () {

 } elseif () {

 }
} elseif ($age == 40) {
 if () {

 } elseif () {

 }
} elseif ($age == 50) {
 if () {

 } elseif () {

 }
} elseif ($age == 60) {
 if () {

 } elseif () {

 }
} elseif ($age == 70) {
 if () {

 } elseif () {

 }
} elseif ($age == 80) {
 if () {

 } elseif () {

 }
}
            $Switching_Uncorrected_Percentile = $db->pselectOne("SELECT percentile FROM DKEFS_Switching_Total_Uncorrected_Errors_Percentile WHERE raw_score=:raw_score", array("raw_score"=>$Switching_Uncorrected));
//switching total errors scaled score
if (!empty($Switching_Self_Corrected) && !empty($Switching_Uncorrected)) {
            $total_switching_errors = $Switching_Self_Corrected + $Switching_Uncorrected;
}
if ($age == 16) {
 if () {

 } elseif () {

 }
} elseif ($age == 20) {
 if () {

 } elseif () {

 }
} elseif ($age == 30) {
 if () {

 } elseif () {

 }
} elseif ($age == 40) {
 if () {

 } elseif () {

 }
} elseif ($age == 50) {
 if () {

 } elseif () {

 }
} elseif ($age == 60) {
 if () {

 } elseif () {

 }
} elseif ($age == 70) {
 if () {

 } elseif () {

 }
} elseif ($age == 80) {
 if () {

 } elseif () {

 }
}
            $Switching_Total_Errors_Scaled_Score = $db->pselectOne("SELECT percentile FROM DKEFS_Switching_Total_Errors WHERE raw_score=:raw_score", array("raw_score"=>$total_switching_errors));

            $set = array("z_score_Color_Naming_Scaled_Score"=>$z_score_Color_Naming_Scaled_Score, "z_score_Word_Reading_Scaled_Score"=>$z_score_Word_Reading_Scaled_Score, "z_score_Inhibition_Scaled_Score"=>$z_score_Inhibition_Scaled_Score, "z_score_Switching_Scaled_Score"=>$z_score_Switching_Scaled_Score, "Color_Naming_Scaled_Score"=>$Color_Naming_Scaled_Score, "Word_Reading_Scaled_Score"=>$Word_Reading_Scaled_Score, "Inhibition_Scaled_Score"=>$Inhibition_Scaled_Score,"Switching_Scaled_Score"=>$Switching_Scaled_Score,
"Color_Naming_Word_Reading_Composite_Scaled_Score"=>$Color_Naming_Word_Reading_Composite_Scaled_Score,
"Inhibition_vs_Color_Naming_Contrast_Scaled_Score"=>$Inhibition_vs_Color_Naming_Contrast_Scaled_Score,
"Switching_vs_Color_Naming_Word_Reading_Contrast_Scaled_Score"=>$Switching_vs_Color_Naming_Word_Reading_Contrast_Scaled_Score,
"Switching_vs_Inhibition_Contrast_Scaled_Score"=>$Switching_vs_Inhibition_Contrast_Scaled_Score,
"Switching_vs_Color_Naming_Contrast_Scaled_Score"=>$Switching_vs_Color_Naming_Contrast_Scaled_Score,
"Switching_vs_Word_Reading_Contrast_Scaled_Score"=>$Switching_vs_Word_Reading_Contrast_Scaled_Score,
"Color_Naming_Total_Errors_Percentile"=>$Color_Naming_Total_Errors_Percentile,
"Word_Reading_Total_Errors_Percentile"=>$Word_Reading_Total_Errors_Percentile,
"Inhibition_Self_Corrected_Percentile"=>$Inhibition_Self_Corrected_Percentile,
"Inhibition_Uncorrected_Percentile"=>$Inhibition_Uncorrected_Percentile,
"Inhibition_Total_Errors_Scaled_Score"=>$Inhibition_Total_Errors_Scaled_Score,
"Switching_Self_Corrected_Percentile"=>$Switching_Self_Corrected_Percentile,
"Switching_Uncorrected_Percentile"=>$Switching_Uncorrected_Percentile,
"Switching_Total_Errors_Scaled_Score"=>$Switching_Total_Errors_Scaled_Score
);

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
