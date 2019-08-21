<?php 
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/TMT.txt");
$thisField = array();
$table = 'TMT';

$counter = 0;

for( $i = 0; $i < sizeof($fixedLines); $i++ )
{
	if ($i == 0)
	{
		$key = explode("\t", $fixedLines[$i]);

		for ($j = 0; $j < sizeof($key); $j++)
		{
			$field = $key[$j];
			$thisField[$field] = "";
		}
	}

	else
	{

                $config =& NDB_Config::singleton();
                $db =& Database::singleton();

		$fieldNum = 0;
		$data = explode("\t", $fixedLines[$i]);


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

			if ($key == 'SubprojectID') {
                            if ($thisField[$key] == "Naproxen")
				$SubprojectID = "NAP";
                            if ($thisField[$key] == "PreventAD")
                                $SubprojectID = "PRE";
			}

			if ($key == 'Visit_label') {
				$timepoint = (int)filter_var($thisField[$key], FILTER_SANITIZE_NUMBER_INT);
                                $Visit_label = $SubprojectID . "FU" . $timepoint;
			}

                        if ($key == 'Examiner_name') {
                                $name = $thisField[$key];
                                $last_name = end(explode(' ',$name));
                                $Examiner_name = $db->pselectOne("SELECT examinerID FROM examiners WHERE full_name like '%" . $last_name . "'", array());
                                if (empty($Examiner_name)) {
                                    echo "Could not find examinerID for: $name";
                                }
                        }

                        if ($key == 'Candidate_Age') {
                                $Candidate_Age = $thisField[$key];
                        }

                        if ($key == 'Date_taken') {
                                $Date_taken = $thisField[$key];
                        }

                        if ($key == 'Test_Version') {
                                $Test_Version = $thisField[$key];
                        }

                        if ($key == 'test_language') {
                                $test_language = $thisField[$key];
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

                }

                $setData = array("Examiner"=>$Examiner_name,"Data_entry_completion_status"=>"Complete","Candidate_Age"=>$Candidate_Age,"Date_taken"=>$Date_taken,"Test_Version"=>$Test_Version,"test_language"=>$test_language,"TMT_A_time"=>$TMT_A_time,"TMT_A_errors"=>$TMT_A_errors,"TMT_B_time"=>$TMT_B_time,"TMT_B_errors"=>$TMT_B_errors);

                $cid = $db->pselectOne("SELECT CommentID FROM TMT JOIN flag USING (CommentID) JOIN session ON (session.ID=flag.sessionID) JOIN candidate USING (CandID) WHERE candidate.PSCID='{$PSCID}'", array());
                if (!empty($cid)) {
                    $whereData = array("CommentID"=>$cid);
                    $success = $db->update($table, $setData, $whereData);

                    echo "Updated $PSCID $Visit_label!\n";

                    //DDE
                    $cid = "DDE" . $cid;
                    $whereData = array("CommentID"=>$cid);
                    $success = $db->update($table, $setData, $whereData);

                    echo "Updated DDE $PSCID $Visit_label!\n";
                }

	}
}

echo "Rerun scoring for TMT!";

?>
