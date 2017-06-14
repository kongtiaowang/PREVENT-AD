<?php 
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/aps.csv");
$thisField = array();
$table = 'APS';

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

			if ($key == 'month') {
				$month = $thisField[$key];
			}

			if (trim($key) == 'APSwithcsf') {
				$APSwithcsf = trim($thisField[$key]);
			}

                }

		$config =& NDB_Config::singleton();
		$db =& Database::singleton();

                $visit = "";
                switch ($month) {
                    case 0:
                        $visit = "NAPBL00";
                        break;
                    case 3:
                        $visit = "NAPFU03";
                        break;
                    case 12:
                        $visit = "NAPFU12";
                        break;
                    case 24:
                        $visit = "NAPFU24";
                        break;
                    default:
                        echo "Couldn't parse month";
                        die();
                }

                $candid = $db->pselectOne("SELECT CandID FROM candidate WHERE pscid=:pid", array("pid"=>$pscid));
                $sid = $db->pselectOne("SELECT ID FROM session WHERE CandID=:cid AND Visit_label=:vlabel", array("cid"=>$candid, "vlabel"=>$visit));

                if (!empty($sid) && !empty($APSwithcsf)) {
                    $insertData = array('SessionID'=>$sid, 'Main_APS_with_CSF'=>$APSwithcsf);
print_r($insertData);
//                    $success = $db->insert($table, $insertData);
                    echo "Updated!\n";
                } else {
                    echo "Failed for $pscid!";
                }
	}
}

?>
