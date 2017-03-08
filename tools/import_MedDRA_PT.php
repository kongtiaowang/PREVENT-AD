<?php 
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/pt.txt");
$thisField = array();
$table = 'meddra_pt';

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
			if ($key == 'PT_ID') {
				$counter ++;
				$PT_ID = $thisField[$key];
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
