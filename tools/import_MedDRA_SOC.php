<?php 
require_once "generic_includes.php";

$fixedLines = file("/tmp/soc.csv");
$thisField = array();
$table = 'meddra_soc';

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
			if (preg_match("/^\"/", $data[$fieldNum]) && preg_match("/\"$/", $data[$fieldNum])) {
				$data[$fieldNum] = preg_replace("/\"/", "", $data[$fieldNum]);
			}

			if (preg_match("/'/", $data[$fieldNum])) {
				$data[$fieldNum] = preg_replace("/'/", "\'", $data[$fieldNum]);
			}

			$thisField[$key] = $data[$fieldNum];
			$fieldNum++;
		}

		foreach ($thisField as $key=>$value)
		{
			if ($key == 'SOC_ID') {
				$counter ++;
				$SOC_ID = $thisField[$key];
                                }
				echo "-------count: " . $counter ."\n";
				echo "-------SOC_ID: " . $SOC_ID . "\n";
			}

			if ($key == 'SOC_DESCRIPTION') {
				$SOC_DESCRIPTION = $thisField[$key];
			}

			if (trim($key) == 'SOC_ABBREVIATION') {
				$SOC_ABBREVIATION = trim($thisField[$key]);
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
