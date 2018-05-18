<?php
require_once "../../tools/generic_includes.php";

$fixedLines = file("/tmp/updatecsf.csv");
$fields = array();
$thisField = array();
$table = 'LP';

$mappings = array(
		"Tau"=>"tau",
		"b-amyloid"=>"b_amyloid",
		"pTau"=>"ptau",
		);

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


			if ($key == 'CandID') {
				$counter ++;
				$cand = $thisField[$key];
				echo "-------count: " . $counter ."\n";
			}

			if ($key == 'Visit_label')
			{
                                        $visit = null;
                                        $visit = $thisField[$key];
			}

			if ($key == '6plex_ApoE') {
				$old = $thisField[$key];
			}

                        if (strpos($key, 'correction') !== FALSE) {
                           if (trim($thisField[$key]) == 'blank') {
                                $correction = '';
                           } elseif ($thisField[$key] != '' && $thisField[$key] != "\r\n") {
                                $correction = trim($thisField[$key]);
                           }  else {
                                echo "oops **** \n";
                                $correction = NULL;
                           }
                        }

                }


			$config =& NDB_Config::singleton();
			$db =& Database::singleton();

			$commentID = $db->pselectOne("select LP.commentid from LP join flag using (commentid) join session on session.id=flag.sessionid where LP.commentid not like 'DDE_%' and Candid =:candid and visit_label =:vl", array("candid"=>$cand, "vl"=>$visit)); 
			$DDE_commentID = 'DDE_' . $commentID;
			print "Updating CandID: $cand Visit: $visit Old: $old New: $correction for CommentID: $commentID \n";
                        print "Updating CandID: $cand Visit: $visit Old: $old New: $correction for CommentID: $DDE_commentID \n";

			$updateData = array('6plex_ApoE'=>$correction);

			$where = array('CommentID'=>$commentID);
			$where2 = array('CommentID'=>$DDE_commentID);

			//populate fields in LP form
			if (!empty($commentID)) {
//				$success = $DB->update($table, $updateData, $where);
				echo "Updated!\n";
			}
			else {
				echo "Does not exist\n";

			}

			//populate DDE fields in LP form
			if (!empty($DDE_commentID)) {
//				$success2 = $DB->update($table, $updateData, $where2);
				echo "DDE updated!\n";
			}
			else {
				echo "DDE does not exist\n";
			}



	}
}

?>
