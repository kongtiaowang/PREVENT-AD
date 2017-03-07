<?php 
require_once "generic_includes.php";

$fixedLines = file("/tmp/pt.csv");
$thisField = array();
$table = 'meddra_pt';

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
			if ($key == 'PT_ID') {
				$counter ++;
				$PT_ID = $thisField[$key];
                                }
				echo "-------count: " . $counter ."\n";
				echo "-------PT_ID: " . $PT_ID . "\n";
			}

			if ($key == 'PT_DESCRIPTION') {
				$PT_DESCRIPTION = $thisField[$key];
			}

			if (trim($key) == 'SOC_ID') {
				$SOC_ID = trim($thisField[$key]);
			}

                }

		$config =& NDB_Config::singleton();
		$db =& Database::singleton();

                $insertData = array('PT_ID'=>$PT_ID, 'PT_DESCRIPTION'=>$PT_DESCRIPTION, 'SOC_ID'=>$SOC_ID);
                $success = $db->insert($table, $insertData);
                echo "Updated!\n";
	}
}

?>
