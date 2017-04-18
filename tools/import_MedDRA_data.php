<?php 
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/meddra.txt");
$thisField = array();
$table = 'adverse_events';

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
		$fieldNum = 0;
		$data = explode("\t", $fixedLines[$i]);


		foreach ($thisField as $key=>$value)
		{
			$thisField[$key] = $data[$fieldNum];
			$fieldNum++;
		}

		foreach ($thisField as $key=>$value)
		{
			if ($key == 'PSCID') {
				$counter ++;
				$PSCID = $thisField[$key];
				echo "-------count: " . $counter ."\n";
				echo "-------SPSCID: " . $PSCID . "\n";
			}

			if ($key == 'CommentID') {
				$CommentID = $thisField[$key];
			}

                        if ($key == '1_event') {
                                $event = $thisField[$key];
                        }

                        if ($key == 'Preferred_Term') {
                                $pt = $thisField[$key];
                        }

                        if ($key == 'SOC') {
                                $soc = $thisField[$key];
                        }

                }

		$config =& NDB_Config::singleton();
		$db =& Database::singleton();


                $insertData = array('SOC_ID'=>$SOC_ID, 'SOC_DESCRIPTION'=>$SOC_DESCRIPTION, 'SOC_ABBREVIATION'=>$SOC_ABBREVIATION);
                $success = $db->insert($table, $insertData);
                echo "Updated!\n";
	}
}

?>
