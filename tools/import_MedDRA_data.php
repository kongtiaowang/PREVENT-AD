<?php 
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/meddra.tsv");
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
				echo "-------PSCID: " . $PSCID . "\n";
			}

			if ($key == 'CommentID') {
				$CommentID = $thisField[$key];
			}

                        if ($key == '1_event') {
                                $event = $thisField[$key];
                        }

                        if ($key == 'PT_DESCRIPTION') {
                                $pt = $thisField[$key];
                        }

                        if ($key == 'SOC_DESCRIPTION') {
                                $soc = $thisField[$key];
                        }

                }

		$config =& NDB_Config::singleton();
		$db =& Database::singleton();

                if ($pt != "NULL" && $soc != "NULL") {
                    $pt = $db->pselectOne("SELECT PT_ID FROM meddra_pt WHERE PT_DESCRIPTION=:ptd", array("ptd"=>$pt));
                    $soc = $db->pselectOne("SELECT SOC_ID FROM meddra_soc WHERE SOC_DESCRIPTION=:socd", array("socd"=>$soc));
                } else {
                    $pt = null;
                    $soc = null;
                }

                $event_num = explode("_", $event);
                $updateData = array("{$event_num[0]}_meddra_pt"=>$pt, "{$event_num[0]}_meddra_soc"=>$soc);
                $where = array("CommentID"=>$CommentID);
                $success = $db->update($table, $updateData, $where);
                $where = array("CommentID"=>"DDE_" . $CommentID);
                $success = $db->update($table, $updateData, $where);
                echo "Updated!\n";
	}
}

?>
