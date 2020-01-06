<?php 
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/RAVLT.csv");
$thisField = array();
$table = 'RAVLT';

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
                                    $test_language = "eng";
                        }

                        if ($key == 'ListA_Recall1_Correct_Answers') {
                                $ListA_Recall1_Correct_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall1_Repetitions') {
                                $ListA_Recall1_Repetitions = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall1_Uncorrect_Answers') {
                                $ListA_Recall1_Incorrect_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall2_Correct_Answers') {
                                $ListA_Recall2_Correct_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall2_Repetitions') {
                                $ListA_Recall2_Repetitions = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall2_Uncorrect_Answers') {
                                $ListA_Recall2_Incorrect_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall3_Correct_Answers') {
                                $ListA_Recall3_Correct_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall3_Repetitions') {
                                $ListA_Recall3_Repetitions = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall3_Uncorrect_Answers') {
                                $ListA_Recall3_Incorrect_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall4_Correct_Answers') {
                                $ListA_Recall4_Correct_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall4_Repetitions_Answers') {
                                $ListA_Recall4_Repetitions_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall4_Uncorrect_Answers') {
                                $ListA_Recall4_Incorrect_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall5_Correct_Answers') {
                                $ListA_Recall5_Correct_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall5_Repetitions') {
                                $ListA_Recall5_Repetitions = $thisField[$key];
                        }
                        if ($key == 'ListA_Recall5_Uncorrect_Answers') {
                                $ListA_Recall5_Incorrect_Answers = $thisField[$key];
                        }
                        if ($key == 'ListB_Recall_Correct_Answers') {
                                $ListB_Recall_Correct_Answers = $thisField[$key];
                        }
                        if ($key == 'ListB_Recall_Repetitions') {
                                $ListB_Recall_Repetitions = $thisField[$key];
                        }
                        if ($key == 'ListB_Recall_Uncorrect_Answers') {
                                $ListB_Recall_Incorrect_Answers = $thisField[$key];
                        }
                        if ($key == 'ListB_Recall_Intrusions_ListA') {
                                $ListB_Recall_Intrusions_ListA = $thisField[$key];
                        }
                        if ($key == 'ListA_ImmediateRecall_Correct_Answers') {
                                $ListA_ImmediateRecall_Correct_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_ImmediateRecall_Repetitions') {
                                $ListA_ImmediateRecall_Repetitions = $thisField[$key];
                        }
                        if ($key == 'ListA_ImmediateRecall_Uncorrect_Answers') {
                                $ListA_ImmediateRecall_Incorrect_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_ImmediateRecall_Intrusions_ListB') {
                                $ListA_ImmediateRecall_Intrusions_ListB = $thisField[$key];
                        }
                        if ($key == 'ListA_Delayed_Recall_Correct_Answer') {
                                $ListA_Delayed_Recall_Correct_Answer = $thisField[$key];
                        }
                        if ($key == 'ListA_Delayed_Recall_Repetitions') {
                                $ListA_Delayed_Recall_Repetitions = $thisField[$key];
                        }
                        if ($key == 'ListA_Delayed_Recall_Incorrect_Answers') {
                                $ListA_Delayed_Recall_Incorrect_Answers = $thisField[$key];
                        }
                        if ($key == 'ListA_Delayed_Recall_Intrusions_B') {
                                $ListA_Delayed_Recall_Intrusions_B = $thisField[$key];
                        }
                        if ($key == 'List_A_Recognition_Recognized') {
                                $List_A_Recognition_Recognized = $thisField[$key];
                        }
                        if ($key == 'List_A_Recognition_Forgotten') {
                                $List_A_Recognition_Forgotten = $thisField[$key];
                        }
                        if (trim($key) == 'List_A_Recognition_False_Positive') {
                                $List_A_Recognition_False_Positive = trim($thisField[$key]);
                        }

                }

                $setData = array("Examiner"=>$Examiner_name,"Data_entry_completion_status"=>"Complete","Date_taken"=>$Date_taken,"Test_Version"=>$Test_Version,"test_language"=>$test_language,
"ListA_Recall1_Correct_Answers"=>$ListA_Recall1_Correct_Answers,
"ListA_Recall1_Repetitions"=>$ListA_Recall1_Repetitions,
"ListA_Recall1_Incorrect_Answers"=>$ListA_Recall1_Incorrect_Answers,
"ListA_Recall2_Correct_Answers"=>$ListA_Recall2_Correct_Answers,
"ListA_Recall2_Repetitions"=>$ListA_Recall2_Repetitions,
"ListA_Recall2_Incorrect_Answers"=>$ListA_Recall2_Incorrect_Answers,
"ListA_Recall3_Correct_Answers"=>$ListA_Recall3_Correct_Answers,
"ListA_Recall3_Repetitions"=>$ListA_Recall3_Repetitions,
"ListA_Recall3_Incorrect_Answers"=>$ListA_Recall3_Incorrect_Answers,
"ListA_Recall4_Correct_Answers"=>$ListA_Recall4_Correct_Answers,
"ListA_Recall4_Repetitions_Answers"=>$ListA_Recall4_Repetitions_Answers,
"ListA_Recall4_Incorrect_Answers"=>$ListA_Recall4_Incorrect_Answers,
"ListA_Recall5_Correct_Answers"=>$ListA_Recall5_Correct_Answers,
"ListA_Recall5_Repetitions"=>$ListA_Recall5_Repetitions,
"ListA_Recall5_Incorrect_Answers"=>$ListA_Recall5_Incorrect_Answers,
"ListB_Recall_Correct_Answers"=>$ListB_Recall_Correct_Answers,
"ListB_Recall_Repetitions"=>$ListB_Recall_Repetitions,
"ListB_Recall_Incorrect_Answers"=>$ListB_Recall_Incorrect_Answers,
"ListB_Recall_Intrusions_ListA"=>$ListB_Recall_Intrusions_ListA,
"ListA_ImmediateRecall_Correct_Answers"=>$ListA_ImmediateRecall_Correct_Answers,
"ListA_ImmediateRecall_Repetitions"=>$ListA_ImmediateRecall_Repetitions,
"ListA_ImmediateRecall_Incorrect_Answers"=>$ListA_ImmediateRecall_Incorrect_Answers,
"ListA_ImmediateRecall_Intrusions_ListB"=>$ListA_ImmediateRecall_Intrusions_ListB,
"ListA_Delayed_Recall_Correct_Answer"=>$ListA_Delayed_Recall_Correct_Answer,
"ListA_Delayed_Recall_Repetitions"=>$ListA_Delayed_Recall_Repetitions,
"ListA_Delayed_Recall_Incorrect_Answers"=>$ListA_Delayed_Recall_Incorrect_Answers,
"ListA_Delayed_Recall_Intrusions_B"=>$ListA_Delayed_Recall_Intrusions_B,
"List_A_Recognition_Recognized"=>$List_A_Recognition_Recognized,
"List_A_Recognition_Forgotten"=>$List_A_Recognition_Forgotten,
"List_A_Recognition_False_Positive"=>$List_A_Recognition_False_Positive,
                           );
                echo "Looking up $PSCID $Visit_label\n";
                $cid = $db->pselectOne("SELECT RAVLT.CommentID FROM RAVLT JOIN flag USING (CommentID) JOIN session ON (session.ID=flag.sessionID) JOIN candidate USING (CandID) WHERE candidate.PSCID='{$PSCID}' AND Visit_label='{$Visit_label}' AND RAVLT.CommentID NOT LIKE 'DDE%'", array());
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

echo "\n\nRun Candidate Ages!";
echo "\nMass set Data_entry to Complete and Administration to All\n"
?>
