<?php 
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/TMT.csv");
$thisField = array();
$table = 'TMT';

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

                        if ($key == 'TMT_A_time') {
                                $TMT_A_time = $thisField[$key];
                        }
                        if ($key == 'TMT_A_errors') {
                                $TMT_A_errors = $thisField[$key];
                        }
                        if ($key == 'TMT_B_time') {
                                $TMT_B_time = $thisField[$key];
                        }
                        if ($key == 'TMT_B_errors') {
                                $TMT_B_errors = $thisField[$key];
                        }
                        if ($key == 'TMT_Total_Time') {
                                $TMT_Total_Time = $thisField[$key];
                        }
                        if (trim($key) == 'TMT_Total_Error') {
                                $TMT_Total_Error = trim($thisField[$key]);
                        }

                }

                $setData = array("Examiner"=>$Examiner_name,"Data_entry_completion_status"=>"Complete","Date_taken"=>$Date_taken,"Test_Version"=>$Test_Version,"test_language"=>$test_language,
"TMT_A_time"=>$TMT_A_time,
"TMT_A_errors"=>$TMT_A_errors,
"TMT_B_time"=>$TMT_B_time,
"TMT_B_errors"=>$TMT_B_errors,
"TMT_Total_Time"=>$TMT_Total_Time,
"TMT_Total_Error"=>$TMT_Total_Error,
                           );
                echo "Looking up $PSCID $Visit_label\n";
                $cid = $db->pselectOne("SELECT TMT.CommentID FROM TMT JOIN flag USING (CommentID) JOIN session ON (session.ID=flag.sessionID) JOIN candidate USING (CandID) WHERE candidate.PSCID='{$PSCID}' AND Visit_label='{$Visit_label}' AND TMT.CommentID NOT LIKE 'DDE%'", array());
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

echo "\n\nRun Candidate Ages and then mass scoring!";
echo "\nMass set Data_entry to Complete and Administration to All\n"
?>
