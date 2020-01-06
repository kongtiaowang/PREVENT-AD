<?php 
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/DKEFS.csv");
$thisField = array();
$table = 'DKEFS';

$counter = 0;

$config =& NDB_Config::singleton();
$db =& Database::singleton();

for( $i = 0; $i < sizeof($fixedLines); $i++ )
{
	if ($i == 0)
	{
		$key = explode(",", $fixedLines[$i]);

		for ($j = 0; $j < sizeof($key); $j++)
		{
			$field = $key[$j];
			$thisField[$field] = "";
		}
	}

	else
	{

		$fieldNum = 0;
		$data = explode(",", $fixedLines[$i]);


		foreach ($thisField as $key=>$value)
		{
			$thisField[$key] = $data[$fieldNum];
			$fieldNum++;
		}

		foreach ($thisField as $key=>$value)
		{
			if ($key == 'ID') {
				$counter ++;
				$PSCID = $thisField[$key];
				echo "-------count: " . $counter ."\n";
				echo "-------PSCID: " . $PSCID . "\n";
			}

			if ($key == 'Visit_label') {
                                $Visit_label = $thisField[$key];
			}

                        if ($key == 'Examiner_name') {
                                $Examiner_name = $db->pselectOne("SELECT examinerID FROM examiners WHERE full_name='" . $thisField[$key] . "'", array());
                                if (empty($Examiner_name)) {
                                    echo "Could not find examinerID for: " . $thisField[$key] . "\n";
                                }
                        }

                        if ($key == 'Data_entry') {
                                $Data_entry = $thisField[$key];
                        }

                        if ($key == 'Date_taken') {
                                $Date_taken = $thisField[$key];
                        }

                        if ($key == 'Test_Version') {
                                $Test_Version = $thisField[$key];
                        }

                        if ($key == 'test_language') {
                                if (strtolower($thisField[$key]) == "french")
                                    $test_language = "fr";
                                elseif (strtolower($thisField[$key]) == "english")
                                    $test_language = "en";
                        }

                        if ($key == 'Stroop_Condition1_Uncorrected') {
                                $Color_Naming_Uncorrected_Errors = $thisField[$key];
                        }
                        if ($key == 'Stroop_Condition1_Self_Corrected') {
                                $Color_Naming_Self_Corrected_Errors = $thisField[$key];
                        }
                        if ($key == 'Stroop_Condition1_Time') {
                                $Color_Naming_Time = $thisField[$key];
                        }

                        if ($key == 'Stroop_Condition2_Uncorrected_Errors') {
                                $Word_Reading_Uncorrected_Errors = $thisField[$key];
                        }
                        if ($key == 'Stroop_Condition2_Self_Corrected_Errors') {
                                $Word_Reading_Self_Corrected_Errors = $thisField[$key];
                        }
                        if ($key == 'Stroop_Condition2_Time_to_Complete') {
                                $Word_Reading_Time = $thisField[$key];
                        }

                        if ($key == 'Stroop_Condition3_Uncorrected_Errors') {
                                $Inhibition_Uncorrected_Errors = $thisField[$key];
                        }
                        if ($key == 'Stroop_Condition3_Self_Corrected_Errors') {
                                $Inhibition_Self_Corrected_Errors = $thisField[$key];
                        }
                        if ($key == 'Stroop_Condition3_Time_to_Complete') {
                                $Inhibition_Time = $thisField[$key];
                        }

                        if ($key == 'Stroop_Condition4_Uncorrected_Errors') {
                                $Switching_Uncorrected_Errors = $thisField[$key];
                        }
                        if ($key == 'Stroop_Condition4_Self_Corrected_Errors') {
                                $Switching_Self_Corrected_Errors = $thisField[$key];
                        }
                        if ($key == 'Stroop_Condition4_Time_to_Complete') {
                                $Switching_Time = $thisField[$key];
                        }

                        if (trim($key) == 'Stroop_Comments') {
                                $Comments = trim($thisField[$key]);
                        }

                }

                $setData = array("Examiner"=>$Examiner_name,"Data_entry_completion_status"=>"Complete","Date_taken"=>$Date_taken,"Test_Version"=>$Test_Version,"test_language"=>$test_language,
"Color_Naming_Uncorrected_Errors"=>$Color_Naming_Uncorrected_Errors,
"Color_Naming_Self_Corrected_Errors"=>$Color_Naming_Self_Corrected_Errors,
"Color_Naming_Time"=>$Color_Naming_Time,
"Word_Reading_Uncorrected_Errors"=>$Word_Reading_Uncorrected_Errors,
"Word_Reading_Self_Corrected_Errors"=>$Word_Reading_Self_Corrected_Errors,
"Word_Reading_Time"=>$Word_Reading_Time,
"Inhibition_Uncorrected_Errors"=>$Inhibition_Uncorrected_Errors,
"Inhibition_Self_Corrected_Errors"=>$Inhibition_Self_Corrected_Errors,
"Inhibition_Time"=>$Inhibition_Time,
"Switching_Uncorrected_Errors"=>$Switching_Uncorrected_Errors,
"Switching_Self_Corrected_Errors"=>$Switching_Self_Corrected_Errors,
"Switching_Time"=>$Switching_Time,
"Comments"=>$Comments,
                           );
                echo "Looking up $PSCID $Visit_label\n";
                $cid = $db->pselectOne("SELECT DKEFS.CommentID FROM DKEFS JOIN flag USING (CommentID) JOIN session ON (session.ID=flag.sessionID) JOIN candidate USING (CandID) WHERE candidate.PSCID='{$PSCID}' AND Visit_label='{$Visit_label}' AND DKEFS.CommentID NOT LIKE 'DDE%'", array());
                if (!empty($cid)) {
                    $whereData = array("CommentID"=>$cid);
                    $success = $db->update($table, $setData, $whereData);

                    echo "Updated $PSCID $Visit_label!\n";

                    //DDE
                    $cid = "DDE_" . $cid;
                    $whereData = array("CommentID"=>$cid);
                    $success = $db->update($table, $setData, $whereData);

                    echo "Updated DDE $PSCID $Visit_label!\n";
                } else {
                    echo "Could not find instrument row to update! $PSCID $Visit_label\n";
                }

	}
}

echo "\n\nRun Candidate Ages & mass scoring!";
echo "\nMass set Data_entry to Complete and Administration to All\n"
?>
