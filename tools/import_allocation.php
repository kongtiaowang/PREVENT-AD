<?php 
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/allocation.csv");
$thisField = array();
$table = 'participant_status';
$table_history = 'participant_status_history';

$counter = 0;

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
			if ($key == 'pscid') {
				$counter ++;
				$pscid = $thisField[$key];
				echo "-------count: " . $counter ."\n";
				echo "-------PSCID: " . $pscid . "\n";
			}

			if (trim($key) == 'allocation') {
				$allocation = trim($thisField[$key]);
			}

                }

		$config =& NDB_Config::singleton();
		$db =& Database::singleton();

                if ($allocation == "P") {
                    $allocation = "placebo";
                } elseif ($allocation == "N") {
                    $allocation = "naproxen sodium 220 mg b.i.d.";
                }

                $candid = $db->pselectOne("SELECT CandID FROM candidate WHERE pscid=:pid", array("pid"=>$pscid));
                $exists = $db->pselectOne("SELECT 'X' FROM participant_status WHERE CandID=:cid", array("cid"=>$candid));
                $exists_history = $db->pselectOne("SELECT 'X' FROM participant_status_history WHERE CandID=:cid", array("cid"=>$candid));

                if ($exists == "X" && $exists_history == "X") {
                    $updateData = array('naproxen_treatment_assignment'=>$allocation);
                    $where = array("CandID"=>$candid);
//print_r($updateData);print_r($where);
                    $success = $db->update($table, $updateData, $where);
                    $success = $db->update($table_history, $updateData, $where);
                    echo "Updated!\n";
                } else {
                    echo "Failed for $pscid!";
                }
	}
}

?>
