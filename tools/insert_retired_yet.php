<?php
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/retirement.csv");
$fields = array();
$thisField = array();
$table = 'general_information';

$counter = 0;
$commentID = "";
$candID = "";
$PSCID = "";
$sessionID = "";
$visit = "";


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


			if ($key == 'PSCID') {
				$counter ++;
				$pscid = $thisField[$key];
				echo "-------count: " . $counter ."\n";
			}

			if ($key == 'visit_label')
			{
                                        $visit = null;
                                        $visit = $thisField[$key];
			}

                        if (strpos($key, 'retired_yet') !== FALSE) {
                           if (trim($thisField[$key]) == 'NO') {
                                $retired_yet = 'no';
                           } elseif (trim($thisField[$key]) == 'SEMI') {
                                $retired_yet = 'semi_retired';
                           } elseif (trim($thisField[$key]) == 'YES') {
                                $retired_yet = 'yes';
                           }  else {
                                echo "oops **** unable to parse retired yet data\n";
                                $retired_yet = NULL;
                           }
                        }

                }


			$config =& NDB_Config::singleton();
			$db =& Database::singleton();

                        $candid = $db->pselectOne("select candid from candidate where pscid=:pid", array("pid"=>$pscid));
//                        $sid = $db->pselectOne("select id from session where candid=:cid and visit_label=:v", array("cid"=>$candid, "v"=>$visit));

			$commentID = $db->pselectOne("select g.commentid from general_information g join flag using (commentid) join session on session.id=flag.sessionid where g.commentid not like 'DDE_%' and Candid =:candid and visit_label =:vl", array("candid"=>$candid, "vl"=>$visit));

			$DDE_commentID = 'DDE_' . $commentID;
			print "Updating CandID: $candid Visit: $visit New: $retired_yet for CommentID: $commentID \n";
                        print "Updating CandID: $candid Visit: $visit New: $retired_yet for CommentID: $DDE_commentID \n";

			$updateData = array('6_retired_yet'=>$retired_yet);

			$where = array('CommentID'=>$commentID);
			$where2 = array('CommentID'=>$DDE_commentID);

			//populate fields in LP form
			if (!empty($commentID)) {
				$success = $DB->update($table, $updateData, $where);
				echo "Updated!\n";
			}
			else {
				echo "$pscid $visit Does not exist\n";

			}

			//populate DDE fields in LP form
			if (!empty($DDE_commentID)) {
				$success2 = $DB->update($table, $updateData, $where2);
				echo "DDE updated!\n";
			}
			else {
				echo "$pscid $visit DDE does not exist\n";
			}



	}
}

?>
