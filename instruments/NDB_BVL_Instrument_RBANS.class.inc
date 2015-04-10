<?php
require_once('RequiredIf.inc');


class NDB_BVL_Instrument_RBANS extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;
    var $toTen = array(null=>"", "0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9"=>"9", "10"=>"10");
    var $toTwelve = array(null=>"", "0"=>"0", "1"=>"1", "2"=>"2", "3"=>"3", "4"=>"4", "5"=>"5", "6"=>"6", "7"=>"7", "8"=>"8", "9"=>"9", "10"=>"10", "11"=>"11", "12"=>"12");
    var $new_list = array();
    var $primacy_array = array();
    var $mid_array = array();
    var $recency_array = array();
    var $yesNo = array(null=>"", "yes"=>"Yes", "no"=>"No");
    var $list_recognition_words = array();
    var $list_recognition_answer_key = array("yes", "no", "yes", "yes", "no", "no", "no", "yes", "no", "yes", "yes", "no", "yes", "no", "no", "yes", "yes", "no", "yes", "no");
    var $candidate_age = 0;
    var $targets = array(1,3,4,8,10,11,13,16,17,19);
    var $subtest_1_word_repetitions = array();
    var $wordlist = array();
    var $test_version = '';
    var $test_language = '';
    var $keys = '';
    var $zeroToOne = array("0"=>"0", "1"=>"1");
    var $zeroToTwo = array("0"=>"0", "1"=>"1", "2"=>"2");
    var $j = 0;
    var $index = 0;


    var $scoreLabels = array(
            "list_learning_trial1_score",
            "list_learning_trial2_score",
            "list_learning_trial3_score",
            "list_learning_trial4_score",
//no longer being calculated
//            "list_learning_repetitions",
//            "list_learning_intrusions",
            "list_learning_primacy_trial1", 
            "list_learning_mid_trial1",
            "list_learning_recency_trial1",
            "list_learning_primacy", 
            "list_learning_mid",
            "list_learning_recency",
            "list_learning_score",
            "story_memory1_item_score", 
            "story_memory2_item_score", 
            "story_memory3_item_score", 
            "story_memory4_item_score", 
            "story_memory5_item_score", 
            "story_memory6_item_score", 
            "story_memory7_item_score", 
            "story_memory8_item_score", 
            "story_memory9_item_score", 
            "story_memory10_item_score", 
            "story_memory11_item_score", 
            "story_memory12_item_score", 
            "story_memory_primacy_trial1",
            "story_memory_mid_trial1",
            "story_memory_recency_trial1",
            "story_memory_primacy",
            "story_memory_mid",
            "story_memory_recency",
            "story_memory_score",
            "figure_copy_score1",
            "figure_copy_score2",
            "figure_copy_score3",
            "figure_copy_score4",
            "figure_copy_score5",
            "figure_copy_score6",
            "figure_copy_score7",
            "figure_copy_score8",
            "figure_copy_score9",
            "figure_copy_score10",
            "figure_copy_drawing_score",
            "figure_copy_placement_score",
            "figure_copy_score",
            "line_orientation_score",
            "picture_naming_score",
            "digit_span1_item_score",
            "digit_span2_item_score",
            "digit_span3_item_score",
            "digit_span4_item_score",
            "digit_span5_item_score",
            "digit_span6_item_score",
            "digit_span7_item_score",
            "digit_span8_item_score",
            "digit_span_score",
            "digit_span",
//            "coding_score",
            "list_recall_score", 
            "list_recall_intrusions", 
            "list_recall_repetitions", 
            "list_recall_primacy", 
            "list_recall_mid", 
            "list_recall_recency",
            "list_recall_failure_4",
            "list_recall_failure_3",
            "list_recall_failure_2",
            "list_recognition_score",
            "list_recognition_failure_4",
            "list_recognition_failure_3",
            "list_recognition_failure_2",
            "list_recognition_targets_score",
            "list_recognition_distractors_score",
            "story_recall_primacy",
            "story_recall_mid",
            "story_recall_recency",
            "story_recall_score",
            "story_recall_failure_2",
            "figure_recall_score1",
            "figure_recall_score2",
            "figure_recall_score3",
            "figure_recall_score4",
            "figure_recall_score5",
            "figure_recall_score6",
            "figure_recall_score7",
            "figure_recall_score8",
            "figure_recall_score9",
            "figure_recall_score10",
            "figure_recall_drawing_score",
            "figure_recall_placement_score",
            "figure_recall_score",
            "immediate_memory_index_score",
            "visuospatial_constructional_index_score", 
            "language_index_score", 
            "attention_index_score", 
            "delayed_memory_index_score",
            "ImmMem_VisuospConstr_difference", 
            "ImmMem_Attention_difference", 
            "ImmMem_Language_difference",
            "ImmMem_DelayedMem_difference", 
            "ImmMem_TotalScale_difference", 
            "VisuospConstr_Attention_difference", 
            "VisuospConstr_Language_difference", 
            "VisuospConstr_DelayedMem_difference", 
            "VisuospConstr_TotalScale_difference", 
            "Attention_Lang_difference", 
            "Attention_DelayedMem_difference", 
            "Attention_TotalScale_difference", 
            "Language_DelayedMem_difference", 
            "Language_TotalScale_difference", 
            "DelayedMem_TotalScale_difference",
            "ImmMem_VisuospConstr_stat_sig", 
            "ImmMem_Attention_stat_sig", 
            "ImmMem_Language_stat_sig",
            "ImmMem_DelayedMem_stat_sig", 
            "ImmMem_TotalScale_stat_sig", 
            "VisuospConstr_Attention_stat_sig", 
            "VisuospConstr_Language_stat_sig", 
            "VisuospConstr_DelayedMem_stat_sig", 
            "VisuospConstr_TotalScale_stat_sig", 
            "Attention_Lang_stat_sig", 
            "Attention_DelayedMem_stat_sig", 
            "Attention_TotalScale_stat_sig", 
            "Language_DelayedMem_stat_sig", 
            "Language_TotalScale_stat_sig", 
            "DelayedMem_TotalScale_stat_sig",
            "ImmMem_VisuospConstr_freq_diff_stand_sample", 
            "ImmMem_Attention_freq_diff_stand_sample", 
            "ImmMem_Language_freq_diff_stand_sample",
            "ImmMem_DelayedMem_freq_diff_stand_sample", 
            "ImmMem_TotalScale_freq_diff_stand_sample", 
            "VisuospConstr_Attention_freq_diff_stand_sample", 
            "VisuospConstr_Language_freq_diff_stand_sample", 
            "VisuospConstr_DelayedMem_freq_diff_stand_sample", 
            "VisuospConstr_TotalScale_freq_diff_stand_sample", 
            "Attention_Lang_freq_diff_stand_sample", 
            "Attention_DelayedMem_freq_diff_stand_sample", 
            "Attention_TotalScale_freq_diff_stand_sample", 
            "Language_DelayedMem_freq_diff_stand_sample", 
            "Language_TotalScale_freq_diff_stand_sample", 
            "DelayedMem_TotalScale_freq_diff_stand_sample",
            "total_scale_index_score",
            "verbal_memory_total_intrusions",
            "verbal_memory_total_repetitions",
    		
    		"immediate_memory_index_score_60_69",
    		"visuospatial_constructional_index_score_60_69",
    		"language_index_score_60_69",
    		"attention_index_score_60_69",
    		"delayed_memory_index_score_60_69",
    		"total_scale_index_score_60_69",
    		"ImmMem_VisuospConstr_difference_60_69",
    		"ImmMem_Attention_difference_60_69",
    		"ImmMem_Language_difference_60_69",
    		"ImmMem_DelayedMem_difference_60_69",
    		"ImmMem_TotalScale_difference_60_69",
    		"VisuospConstr_Attention_difference_60_69",
    		"VisuospConstr_Language_difference_60_69",
    		"VisuospConstr_DelayedMem_difference_60_69",
    		"VisuospConstr_TotalScale_difference_60_69",
    		"Attention_Lang_difference_60_69",
    		"Attention_DelayedMem_difference_60_69",
    		"Attention_TotalScale_difference_60_69",
    		"Language_DelayedMem_difference_60_69",
    		"Language_TotalScale_difference_60_69",
    		"DelayedMem_TotalScale_difference_60_69",
    		"ImmMem_VisuospConstr_stat_sig_60_69",
    		"ImmMem_Attention_stat_sig_60_69",
    		"ImmMem_Language_stat_sig_60_69",
    		"ImmMem_DelayedMem_stat_sig_60_69",
    		"ImmMem_TotalScale_stat_sig_60_69",
    		"VisuospConstr_Attention_stat_sig_60_69",
    		"VisuospConstr_Language_stat_sig_60_69",
    		"VisuospConstr_DelayedMem_stat_sig_60_69",
    		"VisuospConstr_TotalScale_stat_sig_60_69",
    		"Attention_Lang_stat_sig_60_69",
    		"Attention_DelayedMem_stat_sig_60_69",
    		"Attention_TotalScale_stat_sig_60_69",
    		"Language_DelayedMem_stat_sig_60_69",
    		"Language_TotalScale_stat_sig_60_69",
    		"DelayedMem_TotalScale_stat_sig_60_69",
    		"ImmMem_VisuospConstr_freq_diff_stand_sample_60_69",
    		"ImmMem_Attention_freq_diff_stand_sample_60_69",
    		"ImmMem_Language_freq_diff_stand_sample_60_69",
    		"ImmMem_DelayedMem_freq_diff_stand_sample_60_69",
    		"ImmMem_TotalScale_freq_diff_stand_sample_60_69",
    		"VisuospConstr_Attention_freq_diff_stand_sample_60_69",
    		"VisuospConstr_Language_freq_diff_stand_sample_60_69",
    		"VisuospConstr_DelayedMem_freq_diff_stand_sample_60_69",
    		"VisuospConstr_TotalScale_freq_diff_stand_sample_60_69",
    		"Attention_Lang_freq_diff_stand_sample_60_69",
    		"Attention_DelayedMem_freq_diff_stand_sample_60_69",
    		"Attention_TotalScale_freq_diff_stand_sample_60_69",
    		"Language_DelayedMem_freq_diff_stand_sample_60_69",
    		"Language_TotalScale_freq_diff_stand_sample_60_69",
    		"DelayedMem_TotalScale_freq_diff_stand_sample_60_69",
    		
            );

    function setupRBANS(){

	$db =& Database::singleton();

        $this->wordlist = array("market"=>"Market", "package"=>"Package", "elbow"=>"Elbow", "apple"=>"Apple", "story"=>"Story", "carpet"=>"Carpet", "bubble"=>"Bubble", "highway"=>"Highway", "saddle"=>"Saddle", "powder"=>"Powder", /*b*/ "candle"=>"Candle", "sugar"=>"Sugar", "wagon"=>"Wagon", "hotel"=>"Hotel", "farmer"=>"Farmer", "village"=>"Village", "sandwich"=>"Sandwich", "feather"=>"Feather", "artist"=>"Artist", "paper"=>"Paper", /*c*/ "sunset"=>"Sunset", "baby"=>"Baby", "perfume"=>"Perfume", "chimney"=>"Chimney", "iron"=>"Iron", "puzzle"=>"Puzzle", "shelter"=>"Shelter", "monkey"=>"Monkey", "football"=>"Football", "penny"=>"Penny", /*d*/ "coffee"=>"Coffee", "jacket"=>"Jacket", "table"=>"Table", "pigeon"=>"Pigeon", "hammer"=>"Hammer", "slipper"=>"Slipper", "barrel"=>"Barrel", "garden"=>"Garden", "wedding"=>"Wedding", "rabbit"=>"Rabbit", /*a french*/ 'mouton'=>'Mouton', 'paquet'=>'Paquet', 'orteil'=>'Orteil', 'melon'=>'Melon', 'recit'=>'Recit', 'tapis'=>'Tapis', 'velo'=>'Velo', 'cadeau'=>'Cadeau', 'cahier'=>'Cahier', 'cousin'=>'Cousin', /*b french*/ 'bougie'=>'Bougie', 'gateau'=>'Gateau', 'wagon2'=>'Wagon', 'maison'=>'Maison', 'tracteur'=>'Tracteur', 'soleil'=>'Soleil', 'sandwich2'=>'Sandwich', 'oiseau'=>'Oiseau', 'acteur'=>'Acteur', 'raisin'=>'Raisin', /*c french*/ 'soiree'=>'Soiree', 'bebe'=>'Bebe', 'parfum'=>'Parfum', 'requin'=>'Requin', 'couteau'=>'Couteau', 'poupee'=>'Poupee', 'abri'=>'Abri', 'renard'=>'Renard', 'hockey'=>'Hockey', 'cheveux'=>'Cheveux', /*d french*/ 'bleuet'=>'Bleuet', 'manteau'=>'Manteau', 'poteau'=>'Poteau', 'pigeon2'=>'Pigeon', 'marteau'=>'Marteau', 'trottoir'=>'Trottoir', 'taxi'=>'Taxi', 'jardin'=>'Jardin', 'noel'=>'Noel', 'lapin'=>'Lapin');

	$query_candidate_age = $db->pselectOne("select Candidate_Age from RBANS where CommentId=:cid", array('cid'=>$this->commentID));
	if (!empty($query_candidate_age))
        	$this->candidate_age = floor(($query_candidate_age)/12);
        $this->test_version = $db->pselectOne("SELECT test_version from RBANS where CommentID=:cid", array('cid'=>$this->commentID)); //'A';
        $this->test_language = $db->pselectOne("SELECT test_language from RBANS where CommentID=:cid", array('cid'=>$this->commentID)); //'A';

        //depending on test version, select the appropriate words that make up that list
        for ($i=1; $i<=10; $i++) {
            if ($this->test_version == 'A') {
                if ($this->test_language == 'English') {
                    $this->j=$i;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 0, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
                elseif ($this->test_language == 'French') {
                    $this->j=$i+40;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 40, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
            }
            if ($this->test_version == 'B') {
                if ($this->test_language == 'English') {
                    $this->j=$i+10;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 10, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
                elseif ($this->test_language == 'French') {
                    $this->j=$i+50;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 50, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
            }
            if ($this->test_version == 'C') {
                if ($this->test_language == 'English') {
                    $this->j=$i+20;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 20, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
                elseif ($this->test_language == 'French') {
                    $this->j=$i+60;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 60, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
            }
            if ($this->test_version == 'D') {
                if ($this->test_language == 'English') {
                    $this->j=$i+30;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 30, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
                elseif ($this->test_language == 'French') {
                    $this->j=$i+70;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 70, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
            }

            //null commentID therefore no test_version nor test_language [purpose for ip_output.txt to not break]
            if (empty($this->test_version) && empty($this->test_language)) {
                    $this->new_list = array(null=>"") + $this->wordlist + array("other"=>"Other", "not_answered"=>"Not Answered");
            }

            $this->keys = array_keys($this->wordlist);

	}

        $this->index = $this->j-10;
        if ($this->index<0) { $this->index =0; }
        $this->primacy_array = array_slice($this->wordlist, $this->index, 3);
        $this->mid_array = array_slice($this->wordlist, $this->index+3, 4);
        $this->recency_array = array_slice($this->wordlist, $this->index+7, 3);

    }

    function setupListRecognition(){
        //10. List Recognition
        if ($this->test_version == 'A') {
            if ($this->test_language == 'English') {
                //depending on test version, select the appropriate words that make up that list
                $list_recognition = array("apple"=>"Apple", "honey"=>"Honey", "market"=>"Market", "story"=>"story", "fabric"=>"Fabric", "sailor"=>"Sailor", "velvet"=>"Velvet", "carpet"=>"Carpet", "valley"=>"Valley", "elbow"=>"Elbow", "bubble"=>"Bubble", "prairie"=>"Prairie", "highway"=>"Highway", "oyster"=>"Oyster", "student"=>"Student", "saddle"=>"Saddle", "powder"=>"Powder", "angel"=>"Angel", "package"=>"Package", "meadow"=>"Meadow");
            }
            elseif ($this->test_language == 'French') {
                $list_recognition = array("melon"=>"Melon", "yogourt"=>"Yogourt", "mouton"=>"Mouton", "recit"=>"Recit", "tissu"=>"Tissu", "canard"=>"Canard", "velours"=>"Velours", "tapis"=>"Tapis", "vallee"=>"Vallee", "orteil"=>"Orteil", "velo"=>"Velo", "prairie"=>"Prairie", "cadeau"=>"Cadeau", "poisson"=>"Poisson", "enfant"=>"Enfant", "cahier"=>"Cahier", "cousin"=>"Cousin", "genou"=>"Genou", "paquet"=>"Paquet", "verger"=>"Verger");
            }
        }
        if ($this->test_version == 'B') {
            if ($this->test_language == 'English') {
                $list_recognition = array("candle"=>"Candle", "metal"=>"Metal", "farmer"=>"Farmer", "paper"=>"Paper", "purple"=>"Purple", "season"=>"Season", "building"=>"Building", "wagon"=>"Wagon", "mirror"=>"Mirror", "sugar"=>"Sugar", "hotel"=>"Hotel", "pupil"=>"Pupil", "artist"=>"Artist", "party"=>"Party", "castle"=>"Castle", "sandwich"=>"Sandwich", "feather"=>"Feather", "summer"=>"Summer", "village"=>"Village", "insect"=>"Insect");
            }
            elseif ($this->test_language == 'French') {
                $list_recognition = array("bougie"=>"Bougie", "metal"=>"Metal", "tracteur"=>"Tracteur", "raisin"=>"Raisin", "menton"=>"Menton", "saison"=>"Saison", "plafond"=>"Plafond", "wagon"=>"Wagon", "miroir"=>"Miroir", "gateau"=>"Gateau", "maison"=>"Maison", "ami"=>"Ami", "acteur"=>"Acteur", "jambon"=>"Jambon", "chateau"=>"Chateau", "sandwich"=>"Sandwich", "oiseau"=>"Oiseau", "printemps"=>"Printemps", "soleil"=>"Soleil", "fourmi"=>"Fourmi");
            }
        }
        if ($this->test_version == 'C') {
            if ($this->test_language == 'English') {
                $list_recognition = array("football"=>"Football", "water"=>"Water", "chimney"=>"Chimney", "monkey"=>"Monkey", "island"=>"Island", "shower"=>"Shower", "button"=>"Button", "iron"=>"Iron", "closet"=>"Closet", "perfume"=>"Perfume", "shelter"=>"Shelter", "quarter"=>"Quarter", "sunset"=>"Sunset", "weapon"=>"Weapon", "supper"=>"Supper", "baby"=>"Baby", "puzzle"=>"Puzzle", "fountain"=>"Fountain", "penny"=>"Penny", "motor"=>"Motor");
            }
            elseif ($this->test_language == 'French') {
                $list_recognition = array("hockey"=>"Hockey", "radeau"=>"Radeau", "requin"=>"Requin", "renard"=>"Renard", "auto"=>"Auto", "maman"=>"Maman", "bouton"=>"Bouton", "couteau"=>"Couteau", "chandail"=>"Chandail", "parfum"=>"Parfum", "abri"=>"Abri", "terrain"=>"Terrain", "soiree"=>"Soiree", "fusil"=>"Fusil", "repas"=>"Repas", "bebe"=>"Bebe", "poupee"=>"Poupee", "gazon"=>"Gazon", "cheveux"=>"cheveux", "moteur"=>"Moteur");
            }
        }
        if ($this->test_version == 'D') {
            if ($this->test_language == 'English') {
                $list_recognition = array("coffee"=>"Coffee", "rattle"=>"Rattle", "jacket"=>"Jacket", "garden"=>"Garden", "teacher"=>"Teacher", "soldier"=>"Soldier", "pillow"=>"Pillow", "hammer"=>"Hammer", "kitchen"=>"Kitchen", "pigeon"=>"Pigeon", "slipper"=>"Slipper", "navy"=>"Navy", "table"=>"Table", "candy"=>"Candy", "winter"=>"Winter", "barrel"=>"Barrel", "rabbit"=>"Rabbit", "nephew"=>"Nephew", "wedding"=>"Wedding", "crystal"=>"Crystal");
            }
            elseif ($this->test_language == 'French') {
                $list_recognition = array("bleuet"=>"Bleuet", "stylo"=>"Stylo", "manteau"=>"Manteau", "jardin"=>"Jardin", "papa"=>"Papa", "soldat"=>"Soldat", "cheval"=>"Cheval", "marteau"=>"Marteau", "divan"=>"Divan", "pigeon"=>"Pigeon", "trottoir"=>"Trottoir", "armee"=>"armee", "poteau"=>"Poteau", "bonbon"=>"Bonbon", "hiver"=>"Hiver", "taxi"=>"Taxi", "lapin"=>"Lapin", "neveu"=>"Neveu", "noel"=>"Noel", "cristal"=>"Cristal");
            }
        }

        $this->list_recognition_words = $list_recognition;

    }


    /*
       insert into test_names values('', 'RBANS', 'Neuropsychometric Testing', '0', '1', NULL);

       INSERT INTO instrument_subtests VALUES('', 'RBANS', 'RBANS_page1', 'Exclusionary Factors', 1);

       insert into test_battery values('', 'RBANS', '18000', '33000', 'Y', 'Visit', '1', NULL, '1');
     */

    /**
     * Array of column names to be ignored by the double data entry conflict detector.
     */
    /**
     * sets up basic data, such as the HTML_Quickform object, and so on.
     *
     * @param string $commentID  the CommentID identifying the data to load
     * @param string $page       if a multipage form, the page to show
     * @return void
     * @access public
     */

    function setup($commentID, $page){

        $this->formType="XIN";
        $this->form = new HTML_Quickform('test_form');
        $this->page = $page;            // page label (number or
        // string - used by
        // user-defined child classes)

        // set the object properties
        $this->testName = "RBANS";           // test_names.Test_name
        $this->table = 'RBANS';              // name of database table corresponding to instrument
        // data keyed by commentID
        $this->commentID = $commentID;

        //The array of dates/timestamps to convert to database dates/timestamps
        //Any HTML_Quickform date elements must be listed here
        $this->dateTimeFields=array("Date_taken");

        //The array of selects with multiple answers allowed
        //Any HTML_Quickform multiple selects must be listed here
        $this->_selectMultipleElements = array();

        // required fields for data entry completion status
        $this->_requiredElements = array('Examiner','list_learning1_trial1','line_orientation1','digit_span1_string1','list_recognition1');
        $this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'Examiner','general_comments'); 

        $this->localDefaults = array_merge($this->localDefaults, array("current_scores_header"=>"<b>Current Scores</b>", "old_scores_header"=>"<b>Old Scores</b>", "trial_1_header"=>"<b>Trial 1</b>", "trial_2_header"=>"<b>Trial 2</b>", "trial_3_header"=>"<b>Trial 3</b>", "trial_4_header"=>"<b>Trial 4</b>", "item_score_header"=>"<b>Item Score</b>", "total_score_header"=>"<b>Total Score</b>", "drawing_header"=>"<b>Drawing</b>", "placement_header"=>"<b>Placement</b>", "first_string_header"=>"<b>1st String Score</b>", "second_string_header"=>"<b>2nd String Score</b>", "score_header"=>"<b>Score</b>", "difference_header"=>"<b>Difference</b>", "stat_sig_header"=>"<b>Stat. Sig. 0.05 Level</b>", "freq_diff_stand_header"=>"<b>Freq. Diff. in Standardization Sample</b>"));

        //		$this->localDefaults = array_merge($this->localDefaults, array("index_score_header"=>"<b>Index Score</b>", "percentile_score_header"=>"<b>Percentile Score</b>"));


	// setup variables for RBANS form
	$this->setupRBANS();

        // setup the form
        $this->_setupForm();

    }

    /**
     * method to build the HTML_Quickform object into a paged form
     *
     * @return void
     * @access private
     */
    function _setupForm(){
        if(ereg("RBANS(_page[0-9]+)",$this->page,$matches)){
            call_user_method($matches[1], &$this);
        } else {
            $this->_main();
        }

        //Defines the call back function for HTML Quickform to use when validating the form.
        $this->form->addFormRule(array(&$this,'XINValidate'));
    }

    /**
     * generates the main page of the form.
     *
     * @return void
     * @access private
     *
     */
    function _main(){
        // display test name
        $this->form->addElement('header', 'instrument_title', "Repeatable Battery for the Assessment of Neuropsychological Status (RBANS)");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        // automatically adds examiner & date of administration
        $this->_addMetadataFields();

        $this->form->addElement("static", null, "</br>");

	$this->form->addElement("textarea", "general_comments", "Comments:", array('cols'=>25, 'rows'=>4));
	$this->XINRegisterRule("general_comments", array("{general_comments}{@}=={@}NEVER_REQUIRED"));

        $this->form->addElement("static", null, "</br>");

        //$this->form->addElement('header', 'null', "Scores");

        $this->form->addElement('static', null, "</br>");
        $group[] =&$this->form->createElement("static", "current_scores_header", "");
        $group[] =&$this->form->createElement("static", "old_scores_header", "");
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        $group[] =&$this->form->createElement("static", "", "");
        $group[] =&$this->form->createElement("static", "", "");
        $this->form->addGroup($group, null, "<b>1. List Learning Scores</b>", $this->_GUIDelimiter, false);
        unset($group);

//        $this->form->addElement('static', "list_learning_score", $this->indent . "<b>Total Score (0-40)</b>");
            $group[] =&$this->form->createElement('static', "list_learning_score", "");
            $group[] =&$this->form->createElement("static", "list_learning_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score (0-40)</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "list_learning_primacy_trial1", $this->indent . "<b>Primacy Trial 1</b>");
            $group[] =&$this->form->createElement('static', "list_learning_primacy_trial1", "");
            $group[] =&$this->form->createElement("static", "1_list_learning_prim_effect", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Primacy Trial 1</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "list_learning_mid_trial1", $this->indent . "<b>Middle Trial 1</b>");
            $group[] =&$this->form->createElement('static', "list_learning_mid_trial1", "");
            $group[] =&$this->form->createElement("static", "1_list_learning_middle", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Middle Trial 1</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "list_learning_recency_trial1", $this->indent . "<b>Recency Trial 1</b>");
            $group[] =&$this->form->createElement('static', "list_learning_recency_trial1", "");
            $group[] =&$this->form->createElement("static", "1_list_learning_recency", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Recency Trial 1</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "list_learning_primacy", $this->indent . "<b>Primacy Total</b>");
            $group[] =&$this->form->createElement('static', "list_learning_primacy", "");
            $group[] =&$this->form->createElement("static", "1_list_learning_prim_effect_total", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Primacy Total</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "list_learning_mid", $this->indent . "<b>Middle Total</b>");
            $group[] =&$this->form->createElement('static', "list_learning_mid", "");
            $group[] =&$this->form->createElement("static", "1_list_learning_middle_total", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Middle Total</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "list_learning_recency", $this->indent . "<b>Recency Total</b>");
            $group[] =&$this->form->createElement('static', "list_learning_recency", "");
            $group[] =&$this->form->createElement("static", "1_list_learning_recency_total", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Recency Total</b>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "list_learning_intrusions", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Intrusions</b>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "list_learning_repetitions", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Repetitions</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "</br>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>2. Story Memory Scores</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "story_memory_score", $this->indent . "<b>Total Score (0-24)</b>");
            $group[] =&$this->form->createElement('static', "story_memory_score", "");
            $group[] =&$this->form->createElement("static", "story_memory_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score (0-24)</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "story_memory_primacy_trial1", $this->indent . "<b>Primacy Trial 1</b>");
            $group[] =&$this->form->createElement('static', "story_memory_primacy_trial1", "");
            $group[] =&$this->form->createElement("static", "2_story_memory_prim_effect", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Primacy Trial 1</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "story_memory_mid_trial1", $this->indent . "<b>Middle Trial 1</b>");
            $group[] =&$this->form->createElement('static', "story_memory_mid_trial1", "");
            $group[] =&$this->form->createElement("static", "2_story_memory_middle", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Middle Trial 1</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "story_memory_recency_trial1", $this->indent . "<b>Recency Trial 1</b>");
            $group[] =&$this->form->createElement('static', "story_memory_recency_trial1", "");
            $group[] =&$this->form->createElement("static", "2_story_memory_recency", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Recency Trial 1</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "story_memory_primacy", $this->indent . "<b>Primacy Total</b>");
            $group[] =&$this->form->createElement('static', "story_memory_primacy", "");
            $group[] =&$this->form->createElement("static", "2_story_memory_prim_effect_total", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Primacy Total</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "story_memory_mid", $this->indent . "<b>Middle Total</b>");
            $group[] =&$this->form->createElement('static', "story_memory_mid", "");
            $group[] =&$this->form->createElement("static", "2_story_memory_middle_total", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Middle Total</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "story_memory_recency", $this->indent . "<b>Recency Total</b>");
            $group[] =&$this->form->createElement('static', "story_memory_recency", "");
            $group[] =&$this->form->createElement("static", "2_story_memory_recency_total", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Recency Total</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "story_memory_intrusions", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Intrusions</b>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "story_memory_repetitions", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Repetitions</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>3. Figure Copy Scores</b>", $this->_GUIDelimiter, false);
            unset($group);


//        $this->form->addElement('static', "figure_copy_score", $this->indent . "<b>Total Score (0-20)</b>");
            $group[] =&$this->form->createElement('static', "figure_copy_score", "");
            $group[] =&$this->form->createElement("static", "figure_copy_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score (0-20)</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>4. Line Orientation Scores</b>", $this->_GUIDelimiter, false);
            unset($group);


//        $this->form->addElement('static', "line_orientation_score", $this->indent . "<b>Total Score (0-20)</b>");
            $group[] =&$this->form->createElement('static', "line_orientation_score", "");
            $group[] =&$this->form->createElement("static", "line_orientation_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score (0-20)</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>5. Picture Naming Scores</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "picture_naming_score", $this->indent . "<b>Total Score (0-10)</b>");
            $group[] =&$this->form->createElement('static', "picture_naming_score", "");
            $group[] =&$this->form->createElement("static", "picture_naming_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score (0-10)</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>6. Semantic Fluency Scores</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "semantic_fluency_score", $this->indent . "<b>Total Score (0-40)</b>");
            $group[] =&$this->form->createElement('static', "semantic_fluency_score", "");
            $group[] =&$this->form->createElement("static", "semantic_fluency_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score (0-40)</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement("static", "semantic_fluency_intrusions", $this->indent . "<b>Intrusions:</b>");
            $group[] =&$this->form->createElement('static', "semantic_fluency_intrusions", "");
            $group[] =&$this->form->createElement("static", "6_semantic_fluency_num_intrusions", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Intrusions:</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement("static", "semantic_fluency_repetitions", $this->indent . "<b>Repetitions:</b>");
            $group[] =&$this->form->createElement('static', "semantic_fluency_repetitions", "");
            $group[] =&$this->form->createElement("static", "6_semantic_fluency_num_repetitions", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Repetitions:</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>7. Digit Span Scores</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "digit_span_score", $this->indent . "<b>Total Score (0-16)</b>");
            $group[] =&$this->form->createElement('static', "digit_span_score", "");
            $group[] =&$this->form->createElement("static", "digit_span_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score (0-16)</b>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "digit_span", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent .  "<b>Digit Span</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>8. Coding Scores</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "coding_score", $this->indent . "<b>Total Score (0-89)</b>");
            $group[] =&$this->form->createElement('static', "coding_score", "");
            $group[] =&$this->form->createElement("static", "coding_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score (0-89)</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>9. List Recall Scores</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement("static", "list_recall_score", $this->indent . "<b>Total Score (0-10)</b>");
            $group[] =&$this->form->createElement('static', "list_recall_score", "");
            $group[] =&$this->form->createElement("static", "list_recall_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score (0-10)</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "list_recall_intrusions", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Intrusions</b>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "list_recall_repetitions", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Repetitions</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement("static", "list_recall_primacy", $this->indent . "<b>Primacy</b>");
            $group[] =&$this->form->createElement('static', "list_recall_primacy", "");
            $group[] =&$this->form->createElement("static", "9_list_recall_prim_effect", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Primacy</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement("static", "list_recall_mid", $this->indent . "<b>Middle</b>");
            $group[] =&$this->form->createElement('static', "list_recall_mid", "");
            $group[] =&$this->form->createElement("static", "9_list_recall_middle", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Middle</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement("static", "list_recall_recency", $this->indent . "<b>Recency</b>");
            $group[] =&$this->form->createElement('static', "list_recall_recency", "");
            $group[] =&$this->form->createElement("static", "9_list_recall_recency", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Recency</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement("static", "list_recall_failure_2", $this->indent . "<b>Failure to recall words said at least 2 times in subtest 1</b>");
            $group[] =&$this->form->createElement('static', "list_recall_failure_2", "");
            $group[] =&$this->form->createElement("static", "9_failure_recall", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Failure to recall words said at least 2 times in subtest 1</b>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "list_recall_failure_3", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Failure to recall words said at least 3 times in subtest 1</b>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "list_recall_failure_4", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Failure to recall words said at least 4 times in subtest 1</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>10. List Recognition Scores</b>", $this->_GUIDelimiter, false);
            unset($group);


//        $this->form->addElement('static', "list_recognition_score", $this->indent . "<b>Total Score</b>");
            $group[] =&$this->form->createElement('static', "list_recognition_score", "");
            $group[] =&$this->form->createElement("static", "list_recognition_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "list_recognition_targets_score", $this->indent . "<b>Targets</b>");
            $group[] =&$this->form->createElement('static', "list_recognition_targets_score", "");
            $group[] =&$this->form->createElement("static", "10_list_recognition_target", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Targets</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "list_recognition_distractors_score", $this->indent . "<b>Distractors</b>");
            $group[] =&$this->form->createElement('static', "list_recognition_distractors_score", "");
            $group[] =&$this->form->createElement("static", "10_list_recognition_n_target", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Distractors</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "list_recognition_failure_2", $this->indent . "<b>Failure to recognize words said at least 2 times in subtest 1</b>");
            $group[] =&$this->form->createElement('static', "list_recognition_failure_2", "");
            $group[] =&$this->form->createElement("static", "10_failure_recognize", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Failure to recognize words said at least 2 times in subtest 1</b>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "list_recognition_failure_3", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Failure to recognize words said at least 3 times in subtest 1</b>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "list_recognition_failure_4", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Failure to recognize words said at least 4 times in subtest 1</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>11. Story Recall Scores</b>", $this->_GUIDelimiter, false);
            unset($group);


//        $this->form->addElement('static', "story_recall_score", $this->indent."<b>Total Score (0-12)</b>");
            $group[] =&$this->form->createElement('static', "story_recall_score", "");
            $group[] =&$this->form->createElement("static", "story_recall_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score (0-12)</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "story_recall_primacy", $this->indent."<b>Primacy</b>");
            $group[] =&$this->form->createElement('static', "story_recall_primacy", "");
            $group[] =&$this->form->createElement("static", "11_story_recall_prim_effect_total", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Primacy</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "story_recall_mid", $this->indent."<b>Middle</b>");
            $group[] =&$this->form->createElement('static', "story_recall_mid", "");
            $group[] =&$this->form->createElement("static", "11_story_recall_middle_total", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Middle</b>", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "story_recall_recency", $this->indent."<b>Recency</b>");
            $group[] =&$this->form->createElement('static', "story_recall_recency", "");
            $group[] =&$this->form->createElement("static", "11_story_recall_recency_total", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Recency</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "story_recall_intrusions", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Intrusions</b>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "story_recall_repetitions", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Repetitions</b>", $this->_GUIDelimiter, false);
            unset($group);


//        $this->form->addElement('static', "story_recall_failure_2", $this->indent."<b>Failure to recall words said at least 2 times in subtest 2</b>");
            $group[] =&$this->form->createElement('static', "story_recall_failure_2", "");
            $group[] =&$this->form->createElement("static", "11_failure_recall", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Failure to recall words said at least 2 times in subtest 2</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>12. Figure Recall Scores</b>", $this->_GUIDelimiter, false);
            unset($group);


//        $this->form->addElement('static', "figure_recall_score", $this->indent."<b>Total Score (0-20)</b>");
            $group[] =&$this->form->createElement('static', "figure_recall_score", "");
            $group[] =&$this->form->createElement("static", "figure_recall_total_score", "");
            $this->form->addGroup($group, null, $this->indent . "<b>Total Score (0-20)</b>", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);
            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent."<b>Index Scores</b>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


//        $this->form->addElement('static', "immediate_memory_index_score", "1. Immediate Memory");
            $group[] =&$this->form->createElement('static', "immediate_memory_index_score", "");
            $group[] =&$this->form->createElement("static", "immediate_memory_score", "");
            $this->form->addGroup($group, null, $this->indent . "1. Immediate Memory", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "visuospatial_constructional_index_score", "2. Visuospatial/Constructional");
            $group[] =&$this->form->createElement('static', "visuospatial_constructional_index_score", "");
            $group[] =&$this->form->createElement("static", "visuospatial_constructional_score", "");
            $this->form->addGroup($group, null, $this->indent . "2. Visuospatial/Constructional", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "language_index_score", "3. Language");
            $group[] =&$this->form->createElement('static', "language_index_score", "");
            $group[] =&$this->form->createElement("static", "language_score", "");
            $this->form->addGroup($group, null, $this->indent . "3. Language", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "attention_index_score", "4. Attention");
            $group[] =&$this->form->createElement('static', "attention_index_score", "");
            $group[] =&$this->form->createElement("static", "attention_score", "");
            $this->form->addGroup($group, null, $this->indent . "4. Attention", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement('static', "delayed_memory_index_score", "5. Delayed Memory");
            $group[] =&$this->form->createElement('static', "delayed_memory_index_score", "");
            $group[] =&$this->form->createElement("static", "delayed_memory_score", "");
            $this->form->addGroup($group, null, $this->indent . "5. Delayed Memory", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


//        $this->form->addElement('static', "total_scale_index_score", "Total Scale Score:");
            $group[] =&$this->form->createElement('static', "total_scale_index_score", "");
            $group[] =&$this->form->createElement("static", "total_scale_score", "");
            $this->form->addGroup($group, null, $this->indent . "Total Scale Score:", $this->_GUIDelimiter, false);
            unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);
            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent."<b>Index Differences</b>", $this->_GUIDelimiter, false);
            unset($group);


        $group[] =&$this->form->createElement("static", "difference_header", "");
        $group[] =&$this->form->createElement("static", "stat_sig_header", "");
        $group[] =&$this->form->createElement("static", "freq_diff_stand_header", "");
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        $index_diff_items = array("ImmMem_VisuospConstr"=>"Immediate Memory - Visuospatial/Constructional", "ImmMem_Attention"=>"Immediate Memory - Attention", "ImmMem_Language"=>"Immediate Memory - Language", "ImmMem_DelayedMem"=>"Immediate Memory - Delayed Memory", "ImmMem_TotalScale"=>"Immediate Memory - Total Scale", "VisuospConstr_Attention"=>"Visuospatial/Constructional - Attention", "VisuospConstr_Language"=>"Visuospatial/constructional - Language", "VisuospConstr_DelayedMem"=>"Visuospatial/Constructional - Delayed Memory", "VisuospConstr_TotalScale"=>"Visuospatial/Constructional - Total Scale", "Attention_Lang"=>"Attention - Language", "Attention_DelayedMem"=>"Attention - Delayed Memory", "Attention_TotalScale"=>"Attention - Total Scale", "Language_DelayedMem"=>"Language - Delayed Memory", "Language_TotalScale"=>"Language - Total Scale", "DelayedMem_TotalScale"=>"Delayed Memory - Total Scale");


        foreach ($index_diff_items as $field=>$value) {
//            $this->form->addElement("static", null, $this->indent."$value");
            $group[] =&$this->form->createElement("static", "{$field}_difference", "");
            $group[] =&$this->form->createElement("static", "{$field}_stat_sig", "");
            $group[] =&$this->form->createElement("static", "{$field}_freq_diff_stand_sample", "");
            $this->form->addGroup($group, null, "$value", $this->_GUIDelimiter, false);
            unset($group);
        }
        
        
            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);
            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent."<b>Index Scores Non-Age Adjusted (<font color='red'>60-69</font>)</b>", $this->_GUIDelimiter, false);
            unset($group);
        

            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);

        
        $group[] =&$this->form->createElement('static', "immediate_memory_index_score_60_69", "");
        $this->form->addGroup($group, null, $this->indent . "1. Immediate Memory", $this->_GUIDelimiter, false);
        unset($group);
        
        $group[] =&$this->form->createElement('static', "visuospatial_constructional_index_score_60_69", "");
        $this->form->addGroup($group, null, $this->indent . "2. Visuospatial/Constructional", $this->_GUIDelimiter, false);
        unset($group);
        
        $group[] =&$this->form->createElement('static', "language_index_score_60_69", "");
        $this->form->addGroup($group, null, $this->indent . "3. Language", $this->_GUIDelimiter, false);
        unset($group);
        
        $group[] =&$this->form->createElement('static', "attention_index_score_60_69", "");
        $this->form->addGroup($group, null, $this->indent . "4. Attention", $this->_GUIDelimiter, false);
        unset($group);
        
        $group[] =&$this->form->createElement('static', "delayed_memory_index_score_60_69", "");
        $this->form->addGroup($group, null, $this->indent . "5. Delayed Memory", $this->_GUIDelimiter, false);
        unset($group);


            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);

        
        $group[] =&$this->form->createElement('static', "total_scale_index_score_60_69", "");
        $group[] =&$this->form->createElement('static', "", "");
        $this->form->addGroup($group, null, $this->indent . "Total Scale Score:", $this->_GUIDelimiter, false);
        unset($group);
        

            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);
            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, $this->indent."<b>Index Differences Non-Age Adjusted (<font color='red'>60-69</font>)</b>", $this->_GUIDelimiter, false);
            unset($group);
        
        
        $group[] =&$this->form->createElement("static", "difference_header", "");
        $group[] =&$this->form->createElement("static", "stat_sig_header", "");
        $group[] =&$this->form->createElement("static", "freq_diff_stand_header", "");
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);
        
        $index_diff_items = array("ImmMem_VisuospConstr"=>"Immediate Memory - Visuospatial/Constructional", "ImmMem_Attention"=>"Immediate Memory - Attention", "ImmMem_Language"=>"Immediate Memory - Language", "ImmMem_DelayedMem"=>"Immediate Memory - Delayed Memory", "ImmMem_TotalScale"=>"Immediate Memory - Total Scale", "VisuospConstr_Attention"=>"Visuospatial/Constructional - Attention", "VisuospConstr_Language"=>"Visuospatial/constructional - Language", "VisuospConstr_DelayedMem"=>"Visuospatial/Constructional - Delayed Memory", "VisuospConstr_TotalScale"=>"Visuospatial/Constructional - Total Scale", "Attention_Lang"=>"Attention - Language", "Attention_DelayedMem"=>"Attention - Delayed Memory", "Attention_TotalScale"=>"Attention - Total Scale", "Language_DelayedMem"=>"Language - Delayed Memory", "Language_TotalScale"=>"Language - Total Scale", "DelayedMem_TotalScale"=>"Delayed Memory - Total Scale");
        
        
        foreach ($index_diff_items as $field=>$value) {
        	$group[] =&$this->form->createElement("static", "{$field}_difference_60_69", "");
        	$group[] =&$this->form->createElement("static", "{$field}_stat_sig_60_69", "");
        	$group[] =&$this->form->createElement("static", "{$field}_freq_diff_stand_sample_60_69", "");
        	$this->form->addGroup($group, null, "$value", $this->_GUIDelimiter, false);
        	unset($group);
        }
        
        
            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);
            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);

            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<b>Total from verbal memory subtests (1, 2, 9, 11) Intrusions & Repetitions</b>", $this->_GUIDelimiter, false);
            unset($group);
            $group[] =&$this->form->createElement('static', "", "");
            $group[] =&$this->form->createElement("static", "", "");
            $this->form->addGroup($group, null, "<br>", $this->_GUIDelimiter, false);
            unset($group);


//        $this->form->addElement("static", "verbal_memory_total_intrusions", $this->indent . "Total verbal # intrusions:");
            $group[] =&$this->form->createElement('static', "verbal_memory_total_intrusions", "");
            $group[] =&$this->form->createElement("static", "total_verbal_num_intrusions", "");
            $this->form->addGroup($group, null, $this->indent . "Total verbal # intrusions:", $this->_GUIDelimiter, false);
            unset($group);

//        $this->form->addElement("static", "verbal_memory_total_repetitions", $this->indent . "Total verbal # repetitions:");
            $group[] =&$this->form->createElement('static', "verbal_memory_total_repetitions", "");
            $group[] =&$this->form->createElement("static", "total_verbal_num_repetitions", "");
            $this->form->addGroup($group, null, $this->indent . "Total verbal # repetitions:", $this->_GUIDelimiter, false);
            unset($group);




    }

    function _page1(){

        $this->form->addElement('header', 'instrument_title', "RBANS");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "<i>Answer the following 2 questions and click save to populate subsequent questions with the appropriate options</i>");
        $this->form->addElement("select", "test_version", "Which version of this test was administered?", array(null=>"", "A"=>"A", "B"=>"B", "C"=>"C", "D"=>"D")); 
        $this->form->addElement("select", "test_language", "Which language was this test administered in?", array(null=>"", "English"=>"English", "French"=>"French")); 
        $this->form->addElement('static', null, "</br>");
    }


    function _page2(){

        $this->form->addElement('header', 'instrument_title', "RBANS");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "<b>1. List Learning</b>");

//        $this->wordlist = array("market"=>"Market", "package"=>"Package", "elbow"=>"Elbow", "apple"=>"Apple", "story"=>"Story", "carpet"=>"Carpet", "bubble"=>"Bubble", "highway"=>"Highway", "saddle"=>"Saddle", "powder"=>"Powder", /*b*/ "candle"=>"Candle", "sugar"=>"Sugar", "wagon"=>"Wagon", "hotel"=>"Hotel", "farmer"=>"Farmer", "village"=>"Village", "sandwich"=>"Sandwich", "feather"=>"Feather", "artist"=>"Artist", "paper"=>"Paper", /*c*/ "sunset"=>"Sunset", "baby"=>"Baby", "perfume"=>"Perfume", "chimney"=>"Chimney", "iron"=>"Iron", "puzzle"=>"Puzzle", "shelter"=>"Shelter", "monkey"=>"Monkey", "football"=>"Football", "penny"=>"Penny", /*d*/ "coffee"=>"Coffee", "jacket"=>"Jacket", "table"=>"Table", "pigeon"=>"Pigeon", "hammer"=>"Hammer", "slipper"=>"Slipper", "barrel"=>"Barrel", "garden"=>"Garden", "wedding"=>"Wedding", "rabbit"=>"Rabbit", /*a french*/ 'mouton'=>'Mouton', 'paquet'=>'Paquet', 'orteil'=>'Orteil', 'melon'=>'Melon', 'recit'=>'Recit', 'tapis'=>'Tapis', 'velo'=>'Velo', 'cadeau'=>'Cadeau', 'cahier'=>'Cahier', 'cousin'=>'Cousin', /*b french*/ 'bougie'=>'Bougie', 'gateau'=>'Gateau', 'wagon2'=>'Wagon', 'maison'=>'Maison', 'tracteur'=>'Tracteur', 'soleil'=>'Soleil', 'sandwich2'=>'Sandwich', 'oiseau'=>'Oiseau', 'acteur'=>'Acteur', 'raisin'=>'Raisin', /*c french*/ 'soiree'=>'Soiree', 'bebe'=>'Bebe', 'parfum'=>'Parfum', 'requin'=>'Requin', 'couteau'=>'Couteau', 'poupee'=>'Poupee', 'abri'=>'Abri', 'renard'=>'Renard', 'hockey'=>'Hockey', 'cheveux'=>'Cheveux', /*d french*/ 'bleuet'=>'Bleuet', 'manteau'=>'Manteau', 'poteau'=>'Poteau', 'pigeon2'=>'Pigeon', 'marteau'=>'Marteau', 'trottoir'=>'Trottoir', 'taxi'=>'Taxi', 'jardin'=>'Jardin', 'noel'=>'Noel', 'lapin'=>'Lapin');

        $db =& Database::singleton();
//	$query_candidate_age = $db->pselectOne("select Candidate_Age from RBANS where CommentId=:cid", array('cid'=>$this->commentID));
//	if (!empty($query_candidate_age))
//        	$this->candidate_age = floor(($query_candidate_age)/12);
//        $this->test_version = $db->pselectOne("SELECT test_version from RBANS where CommentID=:cid", array('cid'=>$this->commentID)); //'A';
//        $this->test_language = $db->pselectOne("SELECT test_language from RBANS where CommentID=:cid", array('cid'=>$this->commentID)); //'A';

        $group[] =&$this->form->createElement("static", "trial_1_header", null);
        $group[] =&$this->form->createElement("static", "trial_2_header", null);
        $group[] =&$this->form->createElement("static", "trial_3_header", null);
        $group[] =&$this->form->createElement("static", "trial_4_header", null);
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);


        //depending on test version, select the appropriate words that make up that list
        for ($i=1; $i<=10; $i++) {
            if ($this->test_version == 'A') {
                if ($this->test_language == 'English') {
                    $this->j=$i;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 0, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
                elseif ($this->test_language == 'French') {
                    $this->j=$i+40;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 40, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
            }
            if ($this->test_version == 'B') {
                if ($this->test_language == 'English') {
                    $this->j=$i+10;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 10, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
                elseif ($this->test_language == 'French') {
                    $this->j=$i+50;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 50, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
            }
            if ($this->test_version == 'C') {
                if ($this->test_language == 'English') {
                    $this->j=$i+20;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 20, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
                elseif ($this->test_language == 'French') {
                    $this->j=$i+60;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 60, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
            }
            if ($this->test_version == 'D') {
                if ($this->test_language == 'English') {
                    $this->j=$i+30;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 30, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
                elseif ($this->test_language == 'French') {
                    $this->j=$i+70;
                    $this->new_list = array(null=>"") + array_slice($this->wordlist, 70, 10) + array("other"=>"Other", "not_answered"=>"Not Answered");
                }
            }

            //null commentID therefore no test_version nor test_language [purpose for ip_output.txt to not break]
            if (empty($this->test_version) && empty($this->test_language)) {
                    $this->new_list = array(null=>"") + $this->wordlist + array("other"=>"Other", "not_answered"=>"Not Answered");
            }


            //get numeric keys of the list
            $this->keys = array_keys($this->wordlist);
            $word = $this->wordlist[$this->keys[$this->j-1]];

            for ($trial=1; $trial<=4; $trial++) {
                    $group[] =&$this->form->createElement("select", "list_learning{$i}_trial$trial", "", $this->new_list);
            }

            //naming group and making the fields in each group(row) required and to show the warning message
            $this->form->addGroup($group, "list_learning{$i}", "$word", $this->_GUIDelimiter, false);
            for ($trial=1; $trial<=4; $trial++) {
            	$this->XINRegisterRule("list_learning{$i}_trial$trial", array("list_learning{$i}_trial$trial{@}=={@}"),"All fields in this row are required","list_learning{$i}");
            }

            unset($group);


            //extra 3 fields
            if($i==10) {
		for($iextra=11;$iextra<=14;$iextra++) {
		    for ($trialextra=1; $trialextra<=4; $trialextra++) {
			    $group[] =&$this->form->createElement("select", "list_learning{$iextra}_trial$trialextra", "", $this->new_list);
		    }
		    $this->form->addGroup($group, "list_learning{$iextra}", "", $this->_GUIDelimiter, false);
		    for ($trialextra=1; $trialextra<=4; $trialextra++) {
			    $this->XINRegisterRule("list_learning{$iextra}_trial$trialextra", array("list_learning{$iextra}_trial$trialextra{@}=={@}"),"All fields in this row are required","list_learning{$iextra}");
		    }
		    unset($group);
		}
            }

        }

        $this->index = $this->j-10;
        if ($this->index<0) { $this->index =0; }
        $this->primacy_array = array_slice($this->wordlist, $this->index, 3);
        $this->mid_array = array_slice($this->wordlist, $this->index+3, 4);
        $this->recency_array = array_slice($this->wordlist, $this->index+7, 3);

        $this->form->addElement('static', null, "</br>");
        $group[] =&$this->form->createElement("static", "list_learning_trial1_score", "", "T1");
        $group[] =&$this->form->createElement("static", "list_learning_trial2_score", "", "T2");
        $group[] =&$this->form->createElement("static", "list_learning_trial3_score", "", "T3");
        $group[] =&$this->form->createElement("static", "list_learning_trial4_score", "", "T4");
	$this->form->addGroup($group, null, "# correct per trial", $this->_GUIDelimiter, false);
        unset($group);

        $twenty = array_combine(range(0, 20), range(0, 20));
        $totwenty = array(null=>"") + $twenty;

        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', "list_learning_score", $this->indent . "<b>Total Score (0-40)</b>");
        $this->form->addElement('static', "list_learning_primacy_trial1", $this->indent . "<b>Primacy Trial 1</b>");
        $this->form->addElement('static', "list_learning_mid_trial1", $this->indent . "<b>Middle Trial 1</b>");
        $this->form->addElement('static', "list_learning_recency_trial1", $this->indent . "<b>Recency Trial 1 </b>");
        $this->form->addElement('static', "list_learning_primacy", $this->indent . "<b>Primacy Total</b>");
        $this->form->addElement('static', "list_learning_mid", $this->indent . "<b>Middle Total</b>");
        $this->form->addElement('static', "list_learning_recency", $this->indent . "<b>Recency Total</b>");
        $this->form->addElement('select', "list_learning_intrusions", $this->indent . "<b>Intrusions</b>",$totwenty);
        $this->form->addElement('select', "list_learning_repetitions", $this->indent . "<b>Repetitions</b>",$totwenty);



        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "<b>2. Story Memory</b>");

        $group[] =&$this->form->createElement("static", "trial_1_header", null);
        $group[] =&$this->form->createElement("static", "trial_2_header", null);
        $group[] =&$this->form->createElement("static", "item_score_header", null);
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);


        for ($i=1; $i<=12; $i++) {
            $group[] =&$this->form->createElement("select", "story_memory{$i}_trial1", "", $this->zeroToOne);
            $group[] =&$this->form->createElement("select", "story_memory{$i}_trial2", "", $this->zeroToOne);
            $group[] =&$this->form->createElement("static", "story_memory{$i}_item_score", "");
            $this->form->addGroup($group, null, "$i", $this->_GUIDelimiter, false);
            unset($group);

            $this->form->addElement('static', null, "<hr>");
        }

        $this->form->addElement('static', "story_memory_score", $this->indent . "<b>Total Score (0-24)</b>");
        $this->form->addElement('static', "story_memory_primacy_trial1", $this->indent . "<b>Primacy Trial 1</b>");
        $this->form->addElement('static', "story_memory_mid_trial1", $this->indent . "<b>Middle Trial 1</b>");
        $this->form->addElement('static', "story_memory_recency_trial1", $this->indent . "<b>Recency Trial 1</b>");
        $this->form->addElement('static', "story_memory_primacy", $this->indent . "<b>Primacy Total</b>");
        $this->form->addElement('static', "story_memory_mid", $this->indent . "<b>Middle Total</b>");
        $this->form->addElement('static', "story_memory_recency", $this->indent . "<b>Recency Total</b>");
        $this->form->addElement('select', "story_memory_intrusions", $this->indent . "<b>Intrusions</b>", $this->toTwelve);
        $this->form->addElement('select', "story_memory_repetitions", $this->indent . "<b>Repetitions</b>", $this->toTwelve);

        $this->form->addElement('static', null, "</br>");

        $this->form->addElement('static', null, "<b>3. Figure Copy</b>");

        $group[] =&$this->form->createElement("static", "drawing_header", "");
        $group[] =&$this->form->createElement("static", "placement_header", "");
        $group[] =&$this->form->createElement("static", "score_header", "");
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        for ($i=1; $i<=10; $i++) {
            $group[] =&$this->form->createElement("select", "figure_copy_drawing{$i}", "", $this->zeroToOne);
            $group[] =&$this->form->createElement("select", "figure_copy_placement{$i}", "", $this->zeroToOne);
            $group[] =&$this->form->createElement("static", "figure_copy_score{$i}", ""); 
            $this->form->addGroup($group, null, "$i", $this->_GUIDelimiter, false);
            unset($group);

            $this->form->addElement('static', null, "<hr>");
        }

        $group[] =&$this->form->createElement("static", "figure_copy_drawing_score", ""); //, $zeroToOne);
        $group[] =&$this->form->createElement("static", "figure_copy_placement_score", ""); //, "", $zeroToOne);
        $this->form->addGroup($group, null, $this->indent . "<b>Total Drawing and Placement Scores (0-10)</b>", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement('static', "figure_copy_score", $this->indent . "<b>Total Score (0-20)</b>");
        $this->form->addElement('static', null, "</br>");

	}

	function _page3(){
        //4. Line Orientation
        $this->form->addElement('static', null, "<b>4. Line Orientation</b>");
        $this->form->addElement('static', null, "</br>");

        for ($i=1; $i<=10; $i++) {
            $this->form->addElement('select', "line_orientation$i", $this->indent . "$i", $this->zeroToTwo);

            $this->form->addElement('static', null, "<hr>");
        }

        $this->form->addElement('static', "line_orientation_score", $this->indent . "<b>Total Score (0-20)</b>");
        $this->form->addElement('static', null, "</br>");

        //5. Picture Naming
        $this->form->addElement('static', null, "<b>5. Picture Naming</b>");
        $this->form->addElement('static', null, "</br>");

        for ($i=1; $i<=10; $i++) {
            $this->form->addElement('select', "picture_naming$i", $this->indent . "$i", $this->zeroToOne);

            $this->form->addElement('static', null, "<hr>");
        }

        $this->form->addElement('static', "picture_naming_score", $this->indent . "<b>Total Score (0-10)</b>");
        $this->form->addElement('static', null, "</br>");

        $fortyfour = array_combine(range(0, 44), range(0, 44));
        $toFortyFour = array(null=>"") + $fortyfour;

        //6. Semantic Fluency
        $this->form->addElement('static', null, "<b>6. Semantic Fluency</b>");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('select', "semantic_fluency_score", $this->indent . "<b>Total Score (0-44)</b>", $toFortyFour);
        $this->form->addElement("select", "semantic_fluency_intrusions", $this->indent . "<b>Intrusions</b>", $this->toTen);
        $this->form->addElement("select", "semantic_fluency_repetitions", $this->indent . "<b>Repetitions</b>", $this->toTen);
        $this->form->addElement('static', null, "</br>");

	}

	function _page4(){
        //7. Digit Span
        $this->form->addElement('static', null, "<b>7. Digit Span</b>");

        $group[] =&$this->form->createElement("static", "first_string_header", null);
        $group[] =&$this->form->createElement("static", "second_string_header", null);
        $group[] =&$this->form->createElement("static", "item_score_header", null);
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        $zeroTwo = array('0'=>'0', '2'=>'2');

        for ($i=1; $i<=8; $i++) {
            $group[] =&$this->form->createElement('select', "digit_span{$i}_string1", "", $zeroTwo);
            $group[] =&$this->form->createElement('select', "digit_span{$i}_string2", "", $this->zeroToOne);
            $group[] =&$this->form->createElement('static', "digit_span{$i}_item_score", "");
            $this->form->addGroup($group, null, "$i", $this->_GUIDelimiter, false);
            unset($group);

            $this->form->addElement('static', null, "<hr>");
        }

        $this->form->addElement('static', "digit_span_score", $this->indent . "<b>Total Score (0-16)</b>");
        $this->form->addElement('static', "digit_span", $this->indent . "<b>Digit Span</b>");
        $this->form->addElement('static', null, "</br>");

        $eightyNine = array_combine(range(0, 89), range(0, 89));
        $toEightyNine = array(null=>"") + $eightyNine;

        //8. Coding
        $this->form->addElement('static', null, "<b>8. Coding</b>");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('select', "coding_score", $this->indent . "<b>Total Score (0-89)</b>", $toEightyNine);
        $this->form->addElement('static', null, "</br>");

        //9. List Recall
        $this->form->addElement('static', null, "<b>9. List Recall</b>");
        $this->form->addElement('static', null, "</br>");


        //get numeric keys of the list
        $k = $this->j-10;
        for ($i=1; $i<=10; $i++) {
            $word = $this->wordlist[$this->keys[$k]];
            $this->form->addElement("select", "list_recall{$i}", $this->indent . "$word", $this->new_list);
//            $this->XINRegisterRule("list_recall{$i}", array("list_recall{$i}{@}=={@}NEVER_REQUIRED"));
            $k++;

            $this->form->addElement('static', null, "<hr>");
        }

        //extra 3 words
        for ($i=11; $i<=13; $i++) {
            $this->form->addElement("select", "list_recall{$i}", $this->indent . "", $this->new_list);
            $this->form->addElement('static', null, "<hr>");
        }

        $this->form->addElement("static", "list_recall_score", $this->indent . "<b>Total Score (0-10)</b>");
        $this->form->addElement("static", "list_recall_intrusions", $this->indent . "<b>Intrusions</b>");
        $this->form->addElement("static", "list_recall_repetitions", $this->indent . "<b>Repetitions</b>");
        $this->form->addElement("static", "list_recall_primacy", $this->indent . "<b>Primacy</b>");
        $this->form->addElement("static", "list_recall_mid", $this->indent . "<b>Middle</b>");
        $this->form->addElement("static", "list_recall_recency", $this->indent . "<b>Recency</b>");
        $this->form->addElement("static", "list_recall_failure_2", $this->indent . "<b>Failure to recall words said at least 2 times in subtest 1</b>");
        $this->form->addElement("static", "list_recall_failure_3", $this->indent . "<b>Failure to recall words said at least 3 times in subtest 1</b>");
        $this->form->addElement("static", "list_recall_failure_4", $this->indent . "<b>Failure to recall words said at least 4 times in subtest 1</b>");
        $this->form->addElement('static', null, "</br>");

	}

	function _page5(){
        //10. List Recognition
        $this->form->addElement('static', null, "<b>10. List Recognition</b>");
        $this->form->addElement('static', null, "</br>");

        $this->setupListRecognition();

        $this->keys = array_keys($this->list_recognition_words);
        for ($i=1; $i<21; $i++) {
            $label = $this->list_recognition_words[$this->keys[$i-1]];
            $this->form->addElement("select", "list_recognition$i", $this->indent . $label, $this->yesNo);
            $this->form->addElement('static', null, "<hr>");
        }

        $this->form->addElement('static', "list_recognition_score", $this->indent . "<b>Total Score</b>");
        $this->form->addElement('static', "list_recognition_targets_score", $this->indent . "<b>Targets</b>");
        $this->form->addElement('static', "list_recognition_distractors_score", $this->indent . "<b>Distractors</b>");
        $this->form->addElement('static', "list_recognition_failure_2", $this->indent . "<b>Failure to recognize words said at least 2 times in subtest 1</b>");
        $this->form->addElement('static', "list_recognition_failure_3", $this->indent . "<b>Failure to recognize words said at least 3 times in subtest 1</b>");
        $this->form->addElement('static', "list_recognition_failure_4", $this->indent . "<b>Failure to recognize words said at least 4 times in subtest 1</b>");
        $this->form->addElement('static', null, "</br>");

        //11. Story Recall
        $this->form->addElement('static', null, "<b>11. Story Recall</b>");
        for ($i=1; $i<13; $i++) {
            $this->form->addElement("select", "story_recall$i", $this->indent . $i, $this->zeroToOne);

            $this->form->addElement('static', null, "<hr>");
        }

        $this->form->addElement('static', "story_recall_score", $this->indent."<b>Total Score (0-12)</b>");
        $this->form->addElement('static', "story_recall_primacy", $this->indent."<b>Primacy</b>");
        $this->form->addElement('static', "story_recall_mid", $this->indent."<b>Middle</b>");
        $this->form->addElement('static', "story_recall_recency", $this->indent."<b>Recency</b>");
        $this->form->addElement('select', "story_recall_intrusions", $this->indent."<b>Intrusions</b>", $this->toTwelve);
        $this->form->addElement('select', "story_recall_repetitions", $this->indent."<b>Repetitions</b>", $this->toTwelve);
        $this->form->addElement('static', "story_recall_failure_2", $this->indent."<b>Failure to recall words said at least 2 times in subtest 2</b>");
        $this->form->addElement('static', null, "</br>");

        //12. Figure Recall
        $this->form->addElement('static', null, "<b>12. Figure Recall</b>");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "</br>");

        $group[] =&$this->form->createElement("static", "drawing_header", "");
        $group[] =&$this->form->createElement("static", "placement_header", "");
        $group[] =&$this->form->createElement("static", "score_header", "");
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);


        for ($i=1; $i<=10; $i++) {
            $group[] =&$this->form->createElement("select", "figure_recall_drawing{$i}", "", $this->zeroToOne);
            $group[] =&$this->form->createElement("select", "figure_recall_placement{$i}", "", $this->zeroToOne);
            $group[] =&$this->form->createElement("static", "figure_recall_score{$i}"); 
            $this->form->addGroup($group, null, "$i", $this->_GUIDelimiter, false);
            unset($group);

            $this->form->addElement('static', null, "<hr>");
        }

        $group[] =&$this->form->createElement("static", "figure_recall_drawing_score", ""); //, $zeroToOne);
        $group[] =&$this->form->createElement("static", "figure_recall_placement_score", ""); //, "", $zeroToOne);
        $this->form->addGroup($group, null, $this->indent . "<b>Total Drawing and Placement Scores (0-10)</b>", $this->_GUIDelimiter, false);
        unset($group);

        $this->form->addElement('static', "figure_recall_score", $this->indent."<b>Total Score (0-20)</b>");

        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "</br>");

        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "<b>Index Scores</b>");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', "immediate_memory_index_score", "1. Immediate Memory");
        $this->form->addElement('static', "visuospatial_constructional_index_score", "2. Visuospatial/Constructional");
        $this->form->addElement('static', "language_index_score", "3. Language");
        $this->form->addElement('static', "attention_index_score", "4. Attention");
        $this->form->addElement('static', "delayed_memory_index_score", "5. Delayed Memory");
        $this->form->addElement('static', null, "</br>");

        $this->form->addElement('static', "total_scale_index_score", "Total Scale Score:");

        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "<b>Index Differences</b>");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "Candidate age: $this->candidate_age");

        $group[] =&$this->form->createElement("static", "difference_header", "");
        $group[] =&$this->form->createElement("static", "stat_sig_header", "");
        $group[] =&$this->form->createElement("static", "freq_diff_stand_header", "");
        $this->form->addGroup($group, null, "", $this->_GUIDelimiter, false);
        unset($group);

        $index_diff_items = array("ImmMem_VisuospConstr"=>"Immediate Memory - Visuospatial/Constructional", "ImmMem_Attention"=>"Immediate Memory - Attention", "ImmMem_Language"=>"Immediate Memory - Language", "ImmMem_DelayedMem"=>"Immediate Memory - Delayed Memory", "ImmMem_TotalScale"=>"Immediate Memory - Total Scale", "VisuospConstr_Attention"=>"Visuospatial/Constructional - Attention", "VisuospConstr_Language"=>"Visuospatial/constructional - Language", "VisuospConstr_DelayedMem"=>"Visuospatial/Constructional - Delayed Memory", "VisuospConstr_TotalScale"=>"Visuospatial/Constructional - Total Scale", "Attention_Lang"=>"Attention - Language", "Attention_DelayedMem"=>"Attention - Delayed Memory", "Attention_TotalScale"=>"Attention - Total Scale", "Language_DelayedMem"=>"Language - Delayed Memory", "Language_TotalScale"=>"Language - Total Scale", "DelayedMem_TotalScale"=>"Delayed Memory - Total Scale");


        foreach ($index_diff_items as $field=>$value) {
            $group[] =&$this->form->createElement("static", "{$field}_difference", "");
            $group[] =&$this->form->createElement("static", "{$field}_stat_sig", "");
            $group[] =&$this->form->createElement("static", "{$field}_freq_diff_stand_sample", "");
            $this->form->addGroup($group, null, "$value", $this->_GUIDelimiter, false);
            unset($group);
        }

        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "</br>");

        $this->form->addElement('static', null, "<b>Total from verbal memory subtests (1, 2, 9, 11) Intrusions & Repetitions</b>");
        $this->form->addElement("static", "verbal_memory_total_intrusions", $this->indent . "Total verbal # intrusions:");
        $this->form->addElement("static", "verbal_memory_total_repetitions", $this->indent . "Total verbal # repetitions:");



        //old
        $perc = array_combine(range(0, 100), range(0, 100));
        $percentages = array(null=>"") + $perc + array("not_answered"=>"Not Answered");
        $oneSixty = array_combine(range(0, 160), range(0, 160));
        $toOneSixty = array(null=>"") + $oneSixty + array("not_answered"=>"Not Answered");

        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "<b>-----------(Old Section - manually entered scores)-----------</b>");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "<b>Raw and Index Scores</b>");
        $this->form->addElement('static', null, "</br>");
        $this->form->addElement('static', null, "<b>Immediate Memory</b>");
        $this->form->addElement("static", "list_learning_total_score", $this->indent . "List learning total score:");
        $this->form->addElement("static", "story_memory_total_score", $this->indent . "Story memory total score:");
        $this->form->addElement("static", "immediate_memory_score", $this->indent . "Immediate memory:");

        $this->form->addElement('static', null, "<b>Visuospatial/Constructional</b>");
        $this->form->addElement("static", "figure_copy_total_score", $this->indent . "Figure copy total score:");
        $this->form->addElement("static", "line_orientation_total_score", $this->indent . "Line orientation total score:");
        $this->form->addElement("static", "visuospatial_constructional_score", $this->indent . "Visuospatial/constructional:");

        $this->form->addElement('static', null, "<b>Language</b>");
        $this->form->addElement("static", "picture_naming_total_score", $this->indent . "Picture naming total score:");
        $this->form->addElement("static", "semantic_fluency_total_score", $this->indent . "Semantic fluency total score:");
        $this->form->addElement("static", "language_score", $this->indent . "Language:");

        $this->form->addElement('static', null, "<b>Attention</b>");
        $this->form->addElement("static", "digit_span_total_score", $this->indent . "Digit span total score:");
        $this->form->addElement("static", "coding_total_score", $this->indent . "Coding total score:");
        $this->form->addElement("static", "attention_score", $this->indent . "Attention:");

        $this->form->addElement('static', null, "<b>Delayed Memory</b>");
        $this->form->addElement("static", "list_recall_total_score", $this->indent . "List recall total score:");
        $this->form->addElement("static", "list_recognition_total_score", $this->indent . "List recognition total score:");
        $this->form->addElement("static", "story_recall_total_score", $this->indent . "Story recall total score:");
        $this->form->addElement("static", "figure_recall_total_score", $this->indent . "Figure recall total score:");
        $this->form->addElement("static", "delayed_memory_score", $this->indent . "Delayed memory:");
        $this->form->addElement('static', null, "</br>");

        $this->form->addElement("static", "total_scale_score", $this->indent . "Total scale:");

        $this->XINRegisterRule('list_learning_total_score', array('list_learning_total_score{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('story_memory_total_score', array('story_memory_total_score{@}=={@}NEVER_REQIURED'));
        $this->XINRegisterRule('immediate_memory_score', array('immediate_memory_score{@}=={@}NEVER_REQUIRED'));

        $this->XINRegisterRule('figure_copy_total_score', array('figure_copy_total_score{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('line_orientation_total_score', array('line_orientation_total_score{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('visuospatial_constructional_score', array('visuospatial_constructional_score{@}=={@}NEVER_REQUIRED'));

        $this->XINRegisterRule('picture_naming_total_score', array('picture_naming_total_score{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('semantic_fluency_total_score', array('semantic_fluency_total_score{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('language_score', array('language_score{@}=={@}NEVER_REQUIRED'));

        $this->XINRegisterRule('digit_span_total_score', array('digit_span_total_score{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('coding_total_score', array('coding_total_score{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('attention_score', array('attention_score{@}=={@}NEVER_REQUIRED'));

        $this->XINRegisterRule('list_recall_total_score', array('list_recall_total_score{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('list_recognition_total_score', array('list_recognition_total_score{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('story_recall_total_score', array('story_recall_total_score{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('figure_recall_total_score', array('figure_recall_total_score{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('delayed_memory_score', array('delayed_memory_score{@}=={@}NEVER_REQUIRED'));

        $this->XINRegisterRule('total_scale_score', array('total_scale_score{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>1. List Learning, 1st trial</b>");
        $this->form->addElement("static", "1_list_learning_prim_effect", $this->indent . "List learning primacy effect:");
        $this->form->addElement("static", "1_list_learning_middle", $this->indent . "List learning middle:");
        $this->form->addElement("static", "1_list_learning_recency", $this->indent . "List learning recency:");
        $this->XINRegisterRule('1_list_learning_prim_effect', array('1_list_learning_prim_effect{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('1_list_learning_middle', array('1_list_learning_middle{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('1_list_learning_recency', array('1_list_learning_recency{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>1. List Learning, total</b>");
        $this->form->addElement("static", "1_list_learning_prim_effect_total", $this->indent . "List learning primacy effect:");
        $this->form->addElement("static", "1_list_learning_middle_total", $this->indent . "List learning middle:");
        $this->form->addElement("static", "1_list_learning_recency_total", $this->indent . "List learning recency:");
        $this->XINRegisterRule('1_list_learning_prim_effect_total', array('1_list_learning_prim_effect_total{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('1_list_learning_middle_total', array('1_list_learning_middle_total{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('1_list_learning_recency_total', array('1_list_learning_recency_total{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>2. Story Memory, 1st trial</b>");
        $this->form->addElement("static", "2_story_memory_prim_effect", $this->indent . "Story memory primacy effect:");
        $this->form->addElement("static", "2_story_memory_middle", $this->indent . "Story memory middle:");
        $this->form->addElement("static", "2_story_memory_recency", $this->indent . "Story memory recency:");
        $this->XINRegisterRule('2_story_memory_prim_effect', array('2_story_memory_prim_effect{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('2_story_memory_middle', array('2_story_memory_middle{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('2_story_memory_recency', array('2_story_memory_recency{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>2. Story Memory, total</b>");
        $this->form->addElement("static", "2_story_memory_prim_effect_total", $this->indent . "Story memory primacy effect:");
        $this->form->addElement("static", "2_story_memory_middle_total", $this->indent . "Story memory middle:");
        $this->form->addElement("static", "2_story_memory_recency_total", $this->indent . "Story memory recency:");
        $this->XINRegisterRule('2_story_memory_prim_effect_total', array('2_story_memory_prim_effect_total{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('2_story_memory_middle_total', array('2_story_memory_middle_total{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('2_story_memory_recency_total', array('2_story_memory_recency_total{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>9. List Recall, total</b>");
        $this->form->addElement("static", "9_list_recall_prim_effect", $this->indent . "List recall primacy effect:");
        $this->form->addElement("static", "9_list_recall_middle", $this->indent . "List recall middle:");
        $this->form->addElement("static", "9_list_recall_recency", $this->indent . "List recall recency:");
        $this->XINRegisterRule('9_list_recall_prim_effect', array('9_list_recall_prim_effect{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('9_list_recall_middle', array('9_list_recall_middle{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('9_list_recall_recency', array('9_list_recall_recency{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>10. List Recognition</b>");
        $this->form->addElement("static", "10_list_recognition_target", $this->indent . "List recognition target:");
        $this->form->addElement("static", "10_list_recognition_n_target", $this->indent . "List recognition n-target:");
        $this->XINRegisterRule('10_list_recognition_target', array('10_list_recognition_target{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('10_list_recognition_n_target', array('10_list_recognition_n_target{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>11. Story Recall, total</b>");
        $this->form->addElement("static", "11_story_recall_prim_effect_total", $this->indent . "Story recall primacy effect:");
        $this->form->addElement("static", "11_story_recall_middle_total", $this->indent . "Story recall middle:");
        $this->form->addElement("static", "11_story_recall_recency_total", $this->indent . "Story recall recency:");
//the below 3 lines can be deleted during clean up, just commenting out for now because removing test_done fields
//        $this->XINRegisterRule('11_story_recall_prim_effect_total', array('test_done{@}=={@}NEVER_REQUIRED'));
//        $this->XINRegisterRule('11_story_recall_middle_total', array('test_done{@}=={@}NEVER_REQUIRED'));
//        $this->XINRegisterRule('11_story_recall_recency_total', array('test_done{@}=={@}NEVER_REQUIRED')); 
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>From working memory to long term memory</b>");
        $this->form->addElement('static', null, "<i>Specify number of words</i>");
        $this->form->addElement("static", "9_failure_recall", $this->indent . "Failure to recall (subtest 9) words repeated at least twice in the learning (subtest 1)");
        $this->form->addElement("static", "10_failure_recognize", $this->indent . "Failure to recognize (subtest 10) words repeated at least twice in the learning (subtest 1)");
        $this->form->addElement("static", "11_failure_recall", $this->indent . "Failure to recall (subtest 11) words repeated twice in the learning (subtest 2)");
        $this->XINRegisterRule('9_failure_recall', array('9_failure_recall{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('10_failure_recognize', array('10_failure_recognize{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('11_failure_recall', array('11_failure_recall{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>6. Semantic Fluency Intrusions and Repetitions</b>");
        $this->form->addElement("static", "6_semantic_fluency_num_intrusions", $this->indent . "Semantic fluency # intrusions:");
        $this->form->addElement("static", "6_semantic_fluency_num_repetitions", $this->indent . "Semantic fluency # repetitions:");
        $this->XINRegisterRule('6_semantic_fluency_num_intrusions', array('6_semantic_fluency_num_intrusions{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('6_semantic_fluency_num_repetitions', array('6_semantic_fluency_num_repetitions{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', null, "<b>Total from verbal memory subtests (1, 2, 9, 11) Intrusions & Repetitions</b>");
        $this->form->addElement("static", "total_verbal_num_intrusions", $this->indent . "Total verbal # intrusions:");
        $this->form->addElement("static", "total_verbal_num_repetitions", $this->indent . "Total verbal # repetitions:");
        $this->XINRegisterRule('total_verbal_num_intrusions', array('total_verbal_num_intrusions{@}=={@}NEVER_REQUIRED'));
        $this->XINRegisterRule('total_verbal_num_repetitions', array('total_verbal_num_repetitions{@}=={@}NEVER_REQUIRED'));
        $this->form->addElement("static", null, "</br>");
        $this->addTextAreaElement("observations", "<b>Observations:</b>", array("observations{@}=={@}NEVER_REQUIRED"));


        $this->form->addElement("static", null, "</br>");
    }

    function score()
    {

        if($this->_determineDataEntryCompletionStatus() == "Incomplete") 
		return;

        //null scores
                $this->_nullScores($this->scoreLabels);

        //get the saved scores
        $db =& Database::singleton();
        if(PEAR::isError($db)) {
            return PEAR::raiseError ("Could not connect to database".$db->getMessage());
        }

        $this->setupListRecognition();

        $list_learning_trial1 = 0;
        $list_learning_trial2 = 0;
        $list_learning_trial3 = 0;
        $list_learning_trial4 = 0;
        $list_learning_trial1_other = 0;
        $list_learning_trial2_other = 0;
        $list_learning_trial3_other = 0;
        $list_learning_trial4_other = 0;
        $repetitions_trial1 = 0; 
        $repetitions_trial2 = 0;
        $repetitions_trial3 = 0;  
        $repetitions_trial4 = 0;
	$list_learning_trial1_not_answered = 0;
	$list_learning_trial2_not_answered = 0;
	$list_learning_trial3_not_answered = 0;
	$list_learning_trial4_not_answered = 0;

        $query_list_learning_trial1 = "SELECT list_learning1_trial1, list_learning2_trial1, list_learning3_trial1, list_learning4_trial1, list_learning5_trial1, list_learning6_trial1, list_learning7_trial1, list_learning8_trial1, list_learning9_trial1, list_learning10_trial1, list_learning11_trial1, list_learning12_trial1, list_learning13_trial1, list_learning14_trial1 FROM $this->table WHERE CommentID = '$this->commentID'";
        $list_learning_trial1_scores = array();
        $db->selectRow($query_list_learning_trial1, $list_learning_trial1_scores);
        if (PEAR::isError($list_learning_trial1_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $submitted_answers = array();

        $list_learning_trial1_unique_scores = array_unique($list_learning_trial1_scores);
        foreach ($list_learning_trial1_unique_scores as $answer) {
            if (array_key_exists($answer, $this->new_list) && (!in_array($answer, $submitted_answers)) && $answer != 'other' && $answer != 'not_answered')  
                $list_learning_trial1++;
            array_push($submitted_answers, $answer);
        }
        foreach ($list_learning_trial1_scores as $answer) {
            if ($answer == 'other')
                $list_learning_trial1_other++;
        }        
        foreach ($list_learning_trial1_scores as $answer) {
            if ($answer == 'not_answered')
                $list_learning_trial1_not_answered++;
        }
        $repetitions_trial1 = 14 - $list_learning_trial1 - $list_learning_trial1_other - $list_learning_trial1_not_answered; 
        unset($submitted_answers);

        $query_list_learning_trial2 = "SELECT list_learning1_trial2, list_learning2_trial2, list_learning3_trial2, list_learning4_trial2, list_learning5_trial2, list_learning6_trial2, list_learning7_trial2, list_learning8_trial2, list_learning9_trial2, list_learning10_trial2, list_learning11_trial2, list_learning12_trial2, list_learning13_trial2, list_learning14_trial2 FROM $this->table WHERE CommentID = '$this->commentID'";

        $list_learning_trial2_scores = array();
        $db->selectRow($query_list_learning_trial2, $list_learning_trial2_scores);
        if (PEAR::isError($list_learning_trial2_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $submitted_answers = array();

        $list_learning_trial2_unique_scores = array_unique($list_learning_trial2_scores);
        foreach ($list_learning_trial2_unique_scores as $answer) {
            if (array_key_exists($answer, $this->new_list) && (!in_array($answer, $submitted_answers)) && $answer != 'other' && $answer != 'not_answered') 
                $list_learning_trial2++;
            array_push($submitted_answers, $answer);
        }
        foreach ($list_learning_trial2_scores as $answer) {
            if ($answer == 'other')
                $list_learning_trial2_other++;
        }        
        foreach ($list_learning_trial2_scores as $answer) {
            if ($answer == 'not_answered')
                $list_learning_trial2_not_answered++;
        }
        $repetitions_trial2 = 14 - $list_learning_trial2 - $list_learning_trial2_other - $list_learning_trial2_not_answered; 
        unset($submitted_answers);

        $query_list_learning_trial3 = "SELECT list_learning1_trial3, list_learning2_trial3, list_learning3_trial3, list_learning4_trial3, list_learning5_trial3, list_learning6_trial3, list_learning7_trial3, list_learning8_trial3, list_learning9_trial3, list_learning10_trial3, list_learning11_trial3, list_learning12_trial3, list_learning13_trial3, list_learning14_trial3 FROM $this->table WHERE CommentID = '$this->commentID'";

        $list_learning_trial3_scores = array();
        $db->selectRow($query_list_learning_trial3, $list_learning_trial3_scores);
        if (PEAR::isError($list_learning_trial3_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $submitted_answers = array();

        $list_learning_trial3_unique_scores = array_unique($list_learning_trial3_scores);
        foreach ($list_learning_trial3_unique_scores as $answer) {
            if (array_key_exists($answer, $this->new_list) && (!in_array($answer, $submitted_answers)) && $answer != 'other' && $answer != 'not_answered') 
                $list_learning_trial3++;
            array_push($submitted_answers, $answer);
        }
        foreach ($list_learning_trial3_scores as $answer) {
            if ($answer == 'other')
                $list_learning_trial3_other++;
        }        
        foreach ($list_learning_trial3_scores as $answer) {
            if ($answer == 'not_answered')
                $list_learning_trial3_not_answered++;
        }
        $repetitions_trial3 = 14 - $list_learning_trial3 - $list_learning_trial3_other - $list_learning_trial3_not_answered; 
        unset($submitted_answers);

        $query_list_learning_trial4 = "SELECT list_learning1_trial4, list_learning2_trial4, list_learning3_trial4, list_learning4_trial4, list_learning5_trial4, list_learning6_trial4, list_learning7_trial4, list_learning8_trial4, list_learning9_trial4, list_learning10_trial4, list_learning11_trial4, list_learning12_trial4, list_learning13_trial4, list_learning14_trial4 FROM $this->table WHERE CommentID = '$this->commentID'";

        $list_learning_trial4_scores = array();
        $db->selectRow($query_list_learning_trial4, $list_learning_trial4_scores);
        if (PEAR::isError($list_learning_trial4_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $submitted_answers = array();

        $list_learning_trial4_unique_scores = array_unique($list_learning_trial4_scores);
        foreach ($list_learning_trial4_unique_scores as $answer) {
            if (array_key_exists($answer, $this->new_list) && (!in_array($answer, $submitted_answers)) && $answer != 'other' && $answer != 'not_answered') 
                $list_learning_trial4++;
            array_push($submitted_answers, $answer);
        }
        foreach ($list_learning_trial4_scores as $answer) {
            if ($answer == 'other')
                $list_learning_trial4_other++;
        }   
        foreach ($list_learning_trial4_scores as $answer) {
            if ($answer == 'not_answered')
                $list_learning_trial4_not_answered++;
        }
        $repetitions_trial4 = 14 - $list_learning_trial4 - $list_learning_trial4_other - $list_learning_trial4_not_answered; 
        unset($submitted_answers);


        $scores["list_learning_trial1_score"] = $list_learning_trial1;
        $scores["list_learning_trial2_score"] = $list_learning_trial2;
        $scores["list_learning_trial3_score"] = $list_learning_trial3;
        $scores["list_learning_trial4_score"] = $list_learning_trial4;
        $scores["list_learning_score"] = $list_learning_trial1 + $list_learning_trial2 + $list_learning_trial3 + $list_learning_trial4;
//        $scores["list_learning_repetitions"] = $repetitions_trial1 + $repetitions_trial2 + $repetitions_trial3 + $repetitions_trial4;
//        $scores["list_learning_intrusions"] = $list_learning_trial1_other + $list_learning_trial2_other + $list_learning_trial3_other + $list_learning_trial4_other;

        $list_learning_primacy1 = 0;
        $list_learning_mid1 = 0;
        $list_learning_recency1 = 0;
        $list_learning_primacy = 0;
        $list_learning_mid = 0;
        $list_learning_recency = 0;

        foreach ($list_learning_trial1_unique_scores as $answer) {
            //check primacy/mid/recency answers
            if (array_key_exists($answer, $this->primacy_array)  && $answer != 'other' && $answer != 'not_answered') {
                $list_learning_primacy1++;
                $list_learning_primacy++;
            }
            if (array_key_exists($answer, $this->mid_array)  && $answer != 'other' && $answer != 'not_answered') {
                $list_learning_mid1++;
                $list_learning_mid++;
            }
            if (array_key_exists($answer, $this->recency_array)  && $answer != 'other' && $answer != 'not_answered') {
                $list_learning_recency1++;
                $list_learning_recency++;
            }
        }
        foreach ($list_learning_trial2_unique_scores as $answer) {
            //check primacy/mid/recency answers
            if (array_key_exists($answer, $this->primacy_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_learning_primacy++;
            if (array_key_exists($answer, $this->mid_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_learning_mid++;
            if (array_key_exists($answer, $this->recency_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_learning_recency++;
        }
        foreach ($list_learning_trial3_unique_scores as $answer) {
            //check primacy/mid/recency answers
            if (array_key_exists($answer, $this->primacy_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_learning_primacy++;
            if (array_key_exists($answer, $this->mid_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_learning_mid++;
            if (array_key_exists($answer, $this->recency_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_learning_recency++;
        }
        foreach ($list_learning_trial4_unique_scores as $answer) {
            //check primacy/mid/recency answers
            if (array_key_exists($answer, $this->primacy_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_learning_primacy++;
            if (array_key_exists($answer, $this->mid_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_learning_mid++;
            if (array_key_exists($answer, $this->recency_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_learning_recency++;
        }

        $scores["list_learning_primacy_trial1"] = round($list_learning_primacy1/3 * 100);
        $scores["list_learning_mid_trial1"] = round($list_learning_mid1/4 * 100);
        $scores["list_learning_recency_trial1"] = round($list_learning_recency1/3 * 100);
        $scores["list_learning_primacy"] = round($list_learning_primacy/12 * 100);
        $scores["list_learning_mid"] = round($list_learning_mid/16 * 100);
        $scores["list_learning_recency"] = round($list_learning_recency/12 * 100);

        //2. Story Memory
        for ($i=1; $i<13; $i++) {
            $query_story_memory_trial1 = "SELECT story_memory{$i}_trial1 FROM $this->table WHERE CommentID = '$this->commentID'";
            $story_memory_trial1 = $db->pselectOne($query_story_memory_trial1,null);
            $query_story_memory_trial2 = "SELECT story_memory{$i}_trial2 FROM $this->table WHERE CommentID = '$this->commentID'";
            $story_memory_trial2 = $db->pselectOne($query_story_memory_trial2,null);
            $scores["story_memory{$i}_item_score"] = $story_memory_trial1 + $story_memory_trial2;
            $scores["story_memory_score"] += $scores["story_memory{$i}_item_score"];
        }

        $story_memory_primacy1 = 0;
        $story_memory_mid1 = 0;
        $story_memory_recency1 = 0;
        $story_memory_primacy = 0;
        $story_memory_mid = 0;
        $story_memory_recency = 0;

        $query_story_memory_primacy1 = "SELECT story_memory1_trial1, story_memory2_trial1, story_memory3_trial1 FROM $this->table WHERE CommentID = '$this->commentID'";
        $story_memory_p1 = $db->pselectRow($query_story_memory_primacy1,null);
        $query_story_memory_mid1 = "SELECT story_memory4_trial1, story_memory5_trial1, story_memory6_trial1, story_memory7_trial1, story_memory8_trial1, story_memory9_trial1 FROM $this->table WHERE CommentID = '$this->commentID'";
        $story_memory_m1 = $db->pselectRow($query_story_memory_mid1,null);
        $query_story_memory_recency1 = "SELECT story_memory10_trial1, story_memory11_trial1, story_memory12_trial1 FROM $this->table WHERE CommentID = '$this->commentID'";
        $story_memory_r1 = $db->pselectRow($query_story_memory_recency1,null);

        $query_story_memory_primacy = "SELECT story_memory1_trial1, story_memory1_trial2, story_memory2_trial1, story_memory2_trial2, story_memory3_trial1, story_memory3_trial2 FROM $this->table WHERE CommentID = '$this->commentID'";
        $story_memory_p = $db->pselectRow($query_story_memory_primacy,null);
        $query_story_memory_mid = "SELECT story_memory4_trial1, story_memory4_trial2, story_memory5_trial1, story_memory5_trial2, story_memory6_trial1, story_memory6_trial2, story_memory7_trial1, story_memory7_trial2, story_memory8_trial1, story_memory8_trial2, story_memory9_trial1, story_memory9_trial2 FROM $this->table WHERE CommentID = '$this->commentID'";
        $story_memory_m = $db->pselectRow($query_story_memory_mid,null);
        $query_story_memory_recency = "SELECT story_memory10_trial1, story_memory10_trial2, story_memory11_trial1, story_memory11_trial2, story_memory12_trial1, story_memory12_trial2 FROM $this->table WHERE CommentID = '$this->commentID'";
        $story_memory_r = $db->pselectRow($query_story_memory_recency,null);

    
        //check primacy/mid/recency answers for trial 1
        foreach ($story_memory_p1 as $field=>$score){
            $story_memory_primacy1 += $score;
        }
        $story_memory_primacy1 = round($story_memory_primacy1/(3) * 100, 0);

        foreach ($story_memory_m1 as $field=>$score){
            $story_memory_mid1 += $score;
        }
        $story_memory_mid1 = round($story_memory_mid1/(6) * 100, 0);

        foreach ($story_memory_r1 as $field=>$score){
            $story_memory_recency1 += $score;
        }
        $story_memory_recency1 = round($story_memory_recency1/(3) * 100,0);



        //check primacy/mid/recency answers total
        foreach ($story_memory_p as $field=>$score){
            $story_memory_primacy += $score;
        }
        $story_memory_primacy = round($story_memory_primacy/(3*2) * 100, 0);

        foreach ($story_memory_m as $field=>$score){
            $story_memory_mid += $score;
        }
        $story_memory_mid = round($story_memory_mid/(6*2) * 100, 0);

        foreach ($story_memory_r as $field=>$score){
            $story_memory_recency += $score;
        }
        $story_memory_recency = round($story_memory_recency/(3*2) * 100,0);

        $scores["story_memory_primacy_trial1"] = $story_memory_primacy1;
        $scores["story_memory_mid_trial1"] = $story_memory_mid1;
        $scores["story_memory_recency_trial1"] = $story_memory_recency1;
        $scores["story_memory_primacy"] = $story_memory_primacy;
        $scores["story_memory_mid"] = $story_memory_mid;
        $scores["story_memory_recency"] = $story_memory_recency;


        //3. Figure Copy
        for ($i=1; $i<11; $i++) {
            $query_figure_copy_drawing = "SELECT figure_copy_drawing$i FROM $this->table WHERE CommentID = '$this->commentID'";
            $figure_copy_drawing = $db->pselectOne($query_figure_copy_drawing,null);
            $scores['figure_copy_drawing_score'] += $figure_copy_drawing;
            $query_figure_copy_placement = "SELECT figure_copy_placement$i FROM $this->table WHERE CommentID = '$this->commentID'";
            $figure_copy_placement = $db->pselectOne($query_figure_copy_placement,null);
            $scores['figure_copy_placement_score'] += $figure_copy_placement;
            $scores["figure_copy_score$i"] = $figure_copy_drawing + $figure_copy_placement;
        }


        for ($i=1; $i<11; $i++) {
            $scores['figure_copy_score'] += $scores["figure_copy_score$i"];
        }

        //4. Line Orientation
        $query_line_orientation = "SELECT line_orientation1, line_orientation2, line_orientation3, line_orientation4, line_orientation5, line_orientation6, line_orientation7, line_orientation8, line_orientation9, line_orientation10 FROM $this->table WHERE CommentID = '$this->commentID'";
        $line_orientation_scores = array();
        $db->selectRow($query_line_orientation, $line_orientation_scores);
        if (PEAR::isError($line_orientation_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }
        $line_orientation_score = 0;

        foreach ($line_orientation_scores as $item_score) {
            $line_orientation_score += $item_score;
        }

        $scores["line_orientation_score"] = $line_orientation_score;

        //5. Picture Naming
        $query_picture_naming = "SELECT picture_naming1, picture_naming2, picture_naming3, picture_naming4, picture_naming5, picture_naming6, picture_naming7, picture_naming8, picture_naming9, picture_naming10 FROM $this->table WHERE CommentID = '$this->commentID'";
        $picture_naming_scores = array();
        $db->selectRow($query_picture_naming, $picture_naming_scores);
        if (PEAR::isError($picture_naming_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }
        $picture_naming_score = 0;

        foreach ($picture_naming_scores as $item_score) {
            $picture_naming_score += $item_score;
        }

        $scores["picture_naming_score"] = $picture_naming_score;

        //7. Digit Span
        $prev_score = false;
        for ($i=1; $i<=8; $i++) {
            $query_digit_span1 = "SELECT digit_span{$i}_string1 FROM $this->table WHERE CommentID = '$this->commentID'";
            $digit_span1 = $db->pselectOne($query_digit_span1,null);
            $query_digit_span2 = "SELECT digit_span{$i}_string2 FROM $this->table WHERE CommentID = '$this->commentID'";
            $digit_span2 = $db->pselectOne($query_digit_span2,null);
            if ($digit_span1 == '2')
                $scores["digit_span{$i}_item_score"] = $digit_span1;
            else 
                $scores["digit_span{$i}_item_score"] = $digit_span2;
            $scores["digit_span_score"] += $scores["digit_span{$i}_item_score"];
	}

	//old digit span algorithm
        //    if ($i > 1) {
        //        $j = $i-1;
        //        $prev_score = $db->pselectOne("SELECT digit_span{$j}_string1 FROM $this->table WHERE CommentID = '$this->commentID'",null);
        //    } else {
        //        $prev_score = $digit_span1;
        //    }
        //    if ($digit_span1 == 0 && $prev_score == 2) {
        //        $scores["digit_span"] = $i-1;
        //    }
           
	//updated digit span algorithm
        for ($i=1; $i<=8; $i++) {
            $query_digit_span1 = "SELECT digit_span{$i}_string1 FROM $this->table WHERE CommentID = '$this->commentID'";
            $digit_span1 = $db->pselectOne($query_digit_span1,null);
            $query_digit_span2 = "SELECT digit_span{$i}_string2 FROM $this->table WHERE CommentID = '$this->commentID'";
            $digit_span2 = $db->pselectOne($query_digit_span2,null);
            if ($digit_span1 == '0' && $digit_span2 == '0' && $i>1) {
                $scores["digit_span"] = $i-1;
		break;
            } else if ($digit_span1 == '0' && $digit_span2 == '0' && $i==1) {
		$scores["digit_span"] = 0;
                break;
            }
	}



        //9. List Recall
        $query_list_recall = "SELECT list_recall1, list_recall2, list_recall3, list_recall4, list_recall5, list_recall6, list_recall7, list_recall8, list_recall9, list_recall10, list_recall11, list_recall12, list_recall13 FROM $this->table WHERE CommentID = '$this->commentID'";
        $list_recall_scores = array();
        $db->selectRow($query_list_recall, $list_recall_scores);
        if (PEAR::isError($list_recall_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $list_recall = 0;
        $list_recall_other = 0;
	$list_recall_not_answered = 0;
        $list_recall_repetitions = 0;
        $list_recall_primacy = 0;
        $list_recall_mid = 0;
        $list_recall_recency = 0;


        $list_recall_unique_scores = array_unique($list_recall_scores);
        foreach ($list_recall_unique_scores as $answer) {
            //check if answer is one of the options
            if (array_key_exists($answer, $this->new_list) && $answer != 'other' && $answer != 'not_answered')
                $list_recall++;
            //check primacy/mid/recency answers
            if (array_key_exists($answer, $this->primacy_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_recall_primacy++;
            if (array_key_exists($answer, $this->mid_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_recall_mid++;
            if (array_key_exists($answer, $this->recency_array)  && $answer != 'other' && $answer != 'not_answered')
                $list_recall_recency++;
        }
        foreach ($list_recall_scores as $answer) {
            if ($answer == 'other')
                $list_recall_other++;
        }

        foreach ($list_recall_scores as $answer) {
            if ($answer == 'not_answered')
                $list_recall_not_answered++;
        }

        $list_recall_repetitions = 13 - $list_recall - $list_recall_other - $list_recall_not_answered; 
        $scores["list_recall_score"] = $list_recall;
        $scores["list_recall_repetitions"] = $list_recall_repetitions;
        $scores["list_recall_intrusions"] = $list_recall_other;
        $scores["list_recall_primacy"] = round($list_recall_primacy/3 * 100,0);
        $scores["list_recall_mid"] = round($list_recall_mid/4 * 100,0);
        $scores["list_recall_recency"] = round($list_recall_recency/3 * 100,0);


        //failure to recall
        $query_list_learning_trial1 = "SELECT list_learning1_trial1, list_learning2_trial1, list_learning3_trial1, list_learning4_trial1, list_learning5_trial1, list_learning6_trial1, list_learning7_trial1, list_learning8_trial1, list_learning9_trial1, list_learning10_trial1 FROM $this->table WHERE CommentID = '$this->commentID'";
        $list_learning_trial1_scores = array();
        $db->selectRow($query_list_learning_trial1, $list_learning_trial1_scores);
        if (PEAR::isError($list_learning_trial1_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_list_learning_trial2 = "SELECT list_learning1_trial2, list_learning2_trial2, list_learning3_trial2, list_learning4_trial2, list_learning5_trial2, list_learning6_trial2, list_learning7_trial2, list_learning8_trial2, list_learning9_trial2, list_learning10_trial2 FROM $this->table WHERE CommentID = '$this->commentID'";

        $list_learning_trial2_scores = array();
        $db->selectRow($query_list_learning_trial2, $list_learning_trial2_scores);
        if (PEAR::isError($list_learning_trial2_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_list_learning_trial3 = "SELECT list_learning1_trial3, list_learning2_trial3, list_learning3_trial3, list_learning4_trial3, list_learning5_trial3, list_learning6_trial3, list_learning7_trial3, list_learning8_trial3, list_learning9_trial3, list_learning10_trial3 FROM $this->table WHERE CommentID = '$this->commentID'";

        $list_learning_trial3_scores = array();
        $db->selectRow($query_list_learning_trial3, $list_learning_trial3_scores);
        if (PEAR::isError($list_learning_trial3_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $query_list_learning_trial4 = "SELECT list_learning1_trial4, list_learning2_trial4, list_learning3_trial4, list_learning4_trial4, list_learning5_trial4, list_learning6_trial4, list_learning7_trial4, list_learning8_trial4, list_learning9_trial4, list_learning10_trial4 FROM $this->table WHERE CommentID = '$this->commentID'";

        $list_learning_trial4_scores = array();
        $db->selectRow($query_list_learning_trial4, $list_learning_trial4_scores);
        if (PEAR::isError($list_learning_trial4_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

        $list_learning_trial1_unique_scores = array_unique($list_learning_trial1_scores);
        $list_learning_trial2_unique_scores = array_unique($list_learning_trial2_scores);
        $list_learning_trial3_unique_scores = array_unique($list_learning_trial3_scores);
        $list_learning_trial4_unique_scores = array_unique($list_learning_trial4_scores);


        $this->subtest_1_word_repetitions = array_fill_keys(array_slice($this->new_list, 1, -1), 0);

        foreach ($this->subtest_1_word_repetitions as $key => &$value) {
            if (in_array(strtolower($key),$list_learning_trial1_unique_scores))
                $value += 1;
            if (in_array(strtolower($key),$list_learning_trial2_unique_scores))
                $value += 1;
            if (in_array(strtolower($key),$list_learning_trial3_unique_scores))
                $value += 1;
            if (in_array(strtolower($key),$list_learning_trial4_unique_scores))
                $value += 1;
            unset($value);
        }


        $query_list_recall = "SELECT list_recall1, list_recall2, list_recall3, list_recall4, list_recall5, list_recall6, list_recall7, list_recall8, list_recall9, list_recall10 FROM $this->table WHERE CommentID = '$this->commentID'";
        $list_recall_scores = array();
        $db->selectRow($query_list_recall, $list_recall_scores);
        if (PEAR::isError($list_recall_scores)) {
            return PEAR::raiseError("Could not retrieve scores: " . $record->getMessage());
        }

	$scores["list_recall_failure_4"] = 0;
	$scores["list_recall_failure_3"] = 0;
	$scores["list_recall_failure_2"] = 0;

        foreach ($this->subtest_1_word_repetitions as $key => $value) {
            if ($value == 4)
                if (!in_array(strtolower($key),$list_recall_scores))
                    $scores["list_recall_failure_4"] += 1;
            if ($value == 3)
                if (!in_array(strtolower($key),$list_recall_scores))
                    $scores["list_recall_failure_3"] += 1;
            if ($value == 2)
                if (!in_array(strtolower($key),$list_recall_scores))
                    $scores["list_recall_failure_2"] += 1;
        }

        $scores["list_recall_failure_3"] += $scores["list_recall_failure_4"];
        $scores["list_recall_failure_2"] += $scores["list_recall_failure_3"];


        //10. List Recognition
        $this->keys = array_keys($this->list_recognition_words);

	$scores["list_recognition_failure_4"] = 0;
	$scores["list_recognition_failure_3"] = 0;
	$scores["list_recognition_failure_2"] = 0;

        for ($i=1; $i<21; $i++) {
            $query_list_recognition = "SELECT list_recognition$i FROM $this->table WHERE CommentID = '$this->commentID'";
            $list_recognition = $db->pselectOne($query_list_recognition,null);
            if ($list_recognition == $this->list_recognition_answer_key[$i-1]) {
                $scores['list_recognition_score'] += 1; 
            }
            if (in_array($i,$this->targets)) {
                if ($list_recognition == 'yes') {
                    $scores['list_recognition_targets_score'] += 1; 
                } elseif ($list_recognition == 'no') {
                    if ($this->subtest_1_word_repetitions[$this->list_recognition_words[$this->keys[$i-1]]] == 4)
                        $scores["list_recognition_failure_4"] += 1;
                    if ($this->subtest_1_word_repetitions[$this->list_recognition_words[$this->keys[$i-1]]] == 3)
                        $scores["list_recognition_failure_3"] += 1;
                    if ($this->subtest_1_word_repetitions[$this->list_recognition_words[$this->keys[$i-1]]] == 2)
                        $scores["list_recognition_failure_2"] += 1;			
                }
            } else {
                if ($list_recognition == 'no') {
                    $scores['list_recognition_distractors_score'] += 1; 
                }
            }
        }

        $scores["list_recognition_failure_3"] += $scores["list_recognition_failure_4"];
        $scores["list_recognition_failure_2"] += $scores["list_recognition_failure_3"];


        //11. Story Recall
        for ($i=1; $i<13; $i++) {
            $query_story_recall = "SELECT story_recall$i FROM $this->table WHERE CommentID = '$this->commentID'";
            $story_recall = $db->pselectOne($query_story_recall,null);
            $scores["story_recall_score"] += $story_recall;
        }

        $story_recall_primacy = 0;
        $story_recall_mid = 0;
        $story_recall_recency = 0;

	$story_recall_failure_2 = 0;

        $query_story_recall_primacy = "SELECT story_recall1, story_recall2, story_recall3 FROM $this->table WHERE CommentID = '$this->commentID'";
        $story_recall_p = $db->pselectRow($query_story_recall_primacy,null);
        $query_story_recall_mid = "SELECT story_recall4, story_recall5, story_recall6, story_recall7, story_recall8, story_recall9 FROM $this->table WHERE CommentID = '$this->commentID'";
        $story_recall_m = $db->pselectRow($query_story_recall_mid,null);
        $query_story_recall_recency = "SELECT story_recall10, story_recall11, story_recall12 FROM $this->table WHERE CommentID = '$this->commentID'";
        $story_recall_r = $db->pselectRow($query_story_recall_recency,null);

        //check primacy/mid/recency answers
        foreach ($story_recall_p as $field=>$score){
            $story_recall_primacy += $score;
        }
        $story_recall_primacy = round($story_recall_primacy/(3) * 100, 0);

        foreach ($story_recall_m as $field=>$score){
            $story_recall_mid += $score;
        }
        $story_recall_mid = round($story_recall_mid/(6) * 100, 0);

        foreach ($story_recall_r as $field=>$score){
            $story_recall_recency += $score;
        }
        $story_recall_recency = round($story_recall_recency/(3) * 100,0);

        $scores["story_recall_primacy"] = $story_recall_primacy;
        $scores["story_recall_mid"] = $story_recall_mid;
        $scores["story_recall_recency"] = $story_recall_recency;
        $scores["story_recall_failure_2"] = $story_recall_failure_2;

        for ($i=1; $i<13; $i++) {
            $query_story_memory_trial1 = "SELECT story_memory{$i}_trial1 FROM $this->table WHERE CommentID = '$this->commentID'";
            $story_memory_trial1 = $db->pselectOne($query_story_memory_trial1,null);
            $query_story_memory_trial2 = "SELECT story_memory{$i}_trial2 FROM $this->table WHERE CommentID = '$this->commentID'";
            $story_memory_trial2 = $db->pselectOne($query_story_memory_trial2,null);
            $scores["story_memory{$i}_item_score"] = $story_memory_trial1 + $story_memory_trial2;

            $query_story_recall = "SELECT story_recall$i FROM $this->table WHERE CommentID = '$this->commentID'";
            $story_recall = $db->pselectOne($query_story_recall,null);

            if ($scores["story_memory{$i}_item_score"] == 2 && $story_recall == 0) {
                $scores["story_recall_failure_2"] += 1;
            }
        }


        //12. Figure Recall
        for ($i=1; $i<11; $i++) {
            $query_figure_recall_drawing = "SELECT figure_recall_drawing$i FROM $this->table WHERE CommentID = '$this->commentID'";
            $figure_recall_drawing = $db->pselectOne($query_figure_recall_drawing,null);
            $scores['figure_recall_drawing_score'] += $figure_recall_drawing;
            $query_figure_recall_placement = "SELECT figure_recall_placement$i FROM $this->table WHERE CommentID = '$this->commentID'";
            $figure_recall_placement = $db->pselectOne($query_figure_recall_placement,null);
            $scores['figure_recall_placement_score'] += $figure_recall_placement;
            $scores["figure_recall_score$i"] = $figure_recall_drawing + $figure_recall_placement;
        }

        for ($i=1; $i<11; $i++) {
            $scores['figure_recall_score'] += $scores["figure_recall_score$i"];
        }

        //Index Scores
        $this->candidate_age = floor(($db->pselectOne("select Candidate_Age from RBANS where CommentId=:cid", array('cid'=>$this->commentID)))/12);
        $age_range = "";
        if ($this->candidate_age >= 50 && $this->candidate_age <= 59) {
            $age_range = "50_59";
        }
        elseif($this->candidate_age >= 60 && $this->candidate_age <= 69) {
            $age_range = "60_69";
        }
        elseif($this->candidate_age >= 70 && $this->candidate_age <= 79) {
            $age_range = "70_79";
        }
        elseif($this->candidate_age >=80 && $this->candidate_age <= 89) {
            $age_range = "80_89";
        }


//        $digit_span_score = $db->pselectOne("SELECT digit_span_score FROM RBANS WHERE CommentID = '$this->commentID'",null);
        $coding_score = $db->pselectOne("SELECT coding_score FROM RBANS WHERE CommentID = '$this->commentID'",null);
        $semantic_fluency_score = $db->pselectOne("SELECT semantic_fluency_score FROM RBANS WHERE CommentID = '$this->commentID'",null);
        $list_story_figure = $scores['list_recall_score'] + $scores['story_recall_score'] + $scores['figure_recall_score'];

        $scores["immediate_memory_index_score"] = $db->pselectOne("SELECT score FROM immediate_memory_index_scores_$age_range where list_learning_ts ='" . $scores['list_learning_score'] . "' AND story_memory_ts ='". $scores['story_memory_score'] . "'",null);
        $scores["visuospatial_constructional_index_score"] =  $db->pselectOne("SELECT score FROM visuospatial_constructional_index_scores_$age_range where figure_copy_ts ='" . $scores['figure_copy_score'] . "' AND line_orientation_ts ='". $scores['line_orientation_score'] . "'",null);
        $scores["language_index_score"]  = $db->pselectOne("SELECT score FROM language_index_scores_$age_range where picture_naming_ts ='" . $scores['picture_naming_score'] . "' AND semantic_fluency_ts ='". $semantic_fluency_score . "'",null);
        $scores["attention_index_score"]  = $db->pselectOne("SELECT score FROM attention_index_scores_$age_range where digit_span_ts ='" . $scores["digit_span_score"] . "' AND coding_ts ='". $coding_score . "'",null);
        $scores["delayed_memory_index_score"]  = $db->pselectOne("SELECT score FROM delayed_memory_index_scores_$age_range where list_recognition_ts ='" . $scores['list_recognition_score'] . "' AND sum_of_list_story_figure_ts =". $list_story_figure,null);

        // statistical significance scores
        $scores["ImmMem_VisuospConstr_stat_sig"] = $db->pselectOne("SELECT imm_vis_con from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["ImmMem_Attention_stat_sig"] = $db->pselectOne("SELECT imm_attn from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["ImmMem_Language_stat_sig"] = $db->pselectOne("SELECT imm_lang from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["ImmMem_DelayedMem_stat_sig"] = $db->pselectOne("SELECT imm_del_mem from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["ImmMem_TotalScale_stat_sig"] = $db->pselectOne("SELECT imm_total_scale from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["VisuospConstr_Attention_stat_sig"] = $db->pselectOne("SELECT vis_con_attn from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["VisuospConstr_Language_stat_sig"] = $db->pselectOne("SELECT vis_con_lang from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["VisuospConstr_DelayedMem_stat_sig"] = $db->pselectOne("SELECT vis_con_del_mem from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["VisuospConstr_TotalScale_stat_sig"] = $db->pselectOne("SELECT vis_con_total_scale from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["Attention_Lang_stat_sig"] = $db->pselectOne("SELECT att_lang from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["Attention_DelayedMem_stat_sig"] = $db->pselectOne("SELECT att_del_mem from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["Attention_TotalScale_stat_sig"] = $db->pselectOne("SELECT att_total_scale from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["Language_DelayedMem_stat_sig"] = $db->pselectOne("SELECT lan_del_mem from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["Language_TotalScale_stat_sig"] = $db->pselectOne("SELECT lan_total_scale from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
        $scores["DelayedMem_TotalScale_stat_sig"] = $db->pselectOne("SELECT del_mem_total_scale from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);


        if(!empty($scores["immediate_memory_index_score"]) && !empty($scores["visuospatial_constructional_index_score"]))
            $scores["ImmMem_VisuospConstr_difference"] = $scores["immediate_memory_index_score"]- $scores["visuospatial_constructional_index_score"];
        if(!empty($scores["immediate_memory_index_score"]) && !empty($scores["attention_index_score"]))
            $scores["ImmMem_Attention_difference"] = $scores["immediate_memory_index_score"] - $scores["attention_index_score"];
        if(!empty($scores["immediate_memory_index_score"]) && !empty($scores["language_index_score"]))
            $scores["ImmMem_Language_difference"] = $scores["immediate_memory_index_score"] - $scores["language_index_score"];
        if(!empty($scores["immediate_memory_index_score"]) && !empty($scores["delayed_memory_index_score"]))
            $scores["ImmMem_DelayedMem_difference"] = $scores["immediate_memory_index_score"] - $scores["delayed_memory_index_score"];

        if(!empty($scores["visuospatial_constructional_index_score"]) && !empty($scores["attention_index_score"]))
            $scores["VisuospConstr_Attention_difference"] = $scores["visuospatial_constructional_index_score"] - $scores["attention_index_score"];
        if(!empty($scores["visuospatial_constructional_index_score"]) && !empty($scores["language_index_score"]))
            $scores["VisuospConstr_Language_difference"] = $scores["visuospatial_constructional_index_score"] - $scores["language_index_score"];
        if(!empty($scores["visuospatial_constructional_index_score"]) && !empty($scores["delayed_memory_index_score"]))
            $scores["VisuospConstr_DelayedMem_difference"] = $scores["visuospatial_constructional_index_score"] - $scores["delayed_memory_index_score"];

        if(!empty($scores["attention_index_score"]) && !empty($scores["language_index_score"]))
            $scores["Attention_Lang_difference"] = $scores["attention_index_score"] - $scores["language_index_score"];
        if(!empty($scores["attention_index_score"]) && !empty($scores["delayed_memory_index_score"]))
            $scores["Attention_DelayedMem_difference"] = $scores["attention_index_score"] - $scores["delayed_memory_index_score"];

        if(!empty($scores["language_index_score"]) && !empty($scores["delayed_memory_index_score"]))
            $scores["Language_DelayedMem_difference"] = $scores["language_index_score"] - $scores["delayed_memory_index_score"];

        //Total scale scores
        if(!empty($scores["language_index_score"]) && !empty($scores["immediate_memory_index_score"]) && !empty($scores["visuospatial_constructional_index_score"]) && !empty($scores["attention_index_score"]) && !empty($scores["delayed_memory_index_score"])) {
            $sum_index_scores = $scores["immediate_memory_index_score"] + $scores["visuospatial_constructional_index_score"] + $scores["attention_index_score"] + $scores["language_index_score"] + $scores["delayed_memory_index_score"];

            $sum_index_scores_ranges = array(788,775,762,749,736,724,712,700,688,676,664,652,640,637,633,629,625,622,620,618,616,614,613,611,609,607,605,603,601,599,597,594,592,589,587,584,581,577,574,571,567,563,560,557,555,552,549,546,543,540,537,534,531,528,524,521,517,514,510,506,500,497,494,491,488,484,480,476,472,469,465,462,459,455,450,445,441,436,431,427,420,415,410,406,403,399,395,392,388,385,381,377,373,368,364,360,356,352,348,344,340,337,334,331,328,320,312,304,296,288,280,272,264,256,248,240,232,224,216,208,200,);

            for ($i=0; $i<sizeof($sum_index_scores_ranges); $i++) {
                if ($sum_index_scores >= $sum_index_scores_ranges[$i]) {
                    $total_scale = $db->pselectOne("SELECT total_scale_of_index_scores from total_scale_index_score_equivalents where sum_of_index_scores=".$sum_index_scores_ranges[$i],null);
                    break;
                }
            }
            $scores["total_scale_index_score"] = $total_scale;
        }


        //Total scale differences
        if(!empty($scores["immediate_memory_index_score"]))
            $scores["ImmMem_TotalScale_difference"] = $scores["immediate_memory_index_score"]- $total_scale;
        if(!empty($scores["visuospatial_constructional_index_score"]))
            $scores["VisuospConstr_TotalScale_difference"] = $scores["visuospatial_constructional_index_score"] - $total_scale;
        if(!empty($scores["attention_index_score"]))
            $scores["Attention_TotalScale_difference"] = $scores["attention_index_score"] - $total_scale;
        if(!empty($scores["language_index_score"]))
            $scores["Language_TotalScale_difference"] = $scores["language_index_score"] - $total_scale;
        if(!empty($scores["delayed_memory_index_score"]))
            $scores["DelayedMem_TotalScale_difference"] = $scores["delayed_memory_index_score"] - $total_scale;


        //Freq difference standardization sample
        $freq_diff_scores = array("ImmMem_VisuospConstr", "ImmMem_Attention", "ImmMem_Language" , "ImmMem_DelayedMem", "ImmMem_TotalScale", "VisuospConstr_Attention", "VisuospConstr_Language", "VisuospConstr_DelayedMem", "VisuospConstr_TotalScale", "Attention_Lang", "Attention_DelayedMem", "Attention_TotalScale", "Language_DelayedMem", "Language_TotalScale", "DelayedMem_TotalScale"); 
        $stand_sample_scores = array("imm_vs_vis_con", "imm_vs_attn", "imm_vs_lang", "imm_vs_del_mem", "imm_vs_total_score", "vis_con_vs_attn", "vis_con_vs_lang", "vis_con_vs_del_mem", "vis_con_vs_total_score", "att_vs_lang", "att_vs_del_mem", "att_vs_total_score", "lan_vs_del_mem", "lan_vs_total_score", "del_mem_vs_total_score");

	//'$index' to include double array'd foreach loop 
        foreach($freq_diff_scores as $index=>$freq_diff_score) {
            $discrepancy = abs($scores[$freq_diff_score."_difference"]);
            //foreach($stand_sample_scores as $stand_sample_score) {
                if ($discrepancy <= '40') {
                    $scores[$freq_diff_score."_freq_diff_stand_sample"] = $db->pselectOne("SELECT $stand_sample_scores[$index] from freq_diff_standardization_sample where discrepancy =:disc", array(':disc'=>$discrepancy));
                } else {
                    $scores[$freq_diff_score."_freq_diff_stand_sample"] = $db->pselectOne("SELECT $stand_sample_scores[$index] from freq_diff_standardization_sample where discrepancy =40",null);
                }
            //}

        }

	//initializing scores to 0
	$list_learning_intrusions_score = 0;
	$story_memory_intrusions_score = 0;
	$list_recall_intrusions_score = 0;
	$story_recall_intrusions_score = 0;
	$list_learning_repetitions_score = 0;
	$story_memory_repetitions_score = 0;
	$list_recall_repetitions_score = 0;
	$story_recall_repetitions_score = 0;

	//Total from verbal memory subtests (1, 2, 9, 11) Intrusions and Repetitions
	//list_learning_intrusions score is now being entered instead of calculated
	//$list_learning_intrusions_score = $scores["list_learning_intrusions"];
	$list_learning_intrusions_score = $db->pselectOne("select list_learning_intrusions from RBANS where CommentId=:cid", array('cid'=>$this->commentID));
	$story_memory_intrusions_score = $db->pselectOne("select story_memory_intrusions from RBANS where CommentId=:cid", array('cid'=>$this->commentID));
	//$list_recall_intrusions is a calculated score
	//$list_recall_intrusions_score = $db->pselectOne("select list_recall_intrusions from RBANS where CommentId=:cid", array('cid'=>$this->commentID));
	$list_recall_intrusions_score = $scores["list_recall_intrusions"];
	$story_recall_intrusions_score = $db->pselectOne("select story_recall_intrusions from RBANS where CommentId=:cid", array('cid'=>$this->commentID));

	$scores["verbal_memory_total_intrusions"] = $list_learning_intrusions_score + $story_memory_intrusions_score + $list_recall_intrusions_score + $story_recall_intrusions_score;

	$list_learning_repetitions_score = $db->pselectOne("select list_learning_repetitions from RBANS where CommentId=:cid", array('cid'=>$this->commentID));
	$story_memory_repetitions_score = $db->pselectOne("select story_memory_repetitions from RBANS where CommentId=:cid", array('cid'=>$this->commentID));
	//list_recall_repetitions is being calculated not entered 
	//$list_recall_repetitions_score = $db->pselectOne("select list_recall_repetitions from RBANS where CommentId=:cid", array('cid'=>$this->commentID));
	$list_recall_repetitions_score = $scores["list_recall_repetitions"];
	$story_recall_repetitions_score = $db->pselectOne("select story_recall_repetitions from RBANS where CommentId=:cid", array('cid'=>$this->commentID));

	$scores["verbal_memory_total_repetitions"] = $list_learning_repetitions_score + $story_memory_repetitions_score + $list_recall_repetitions_score + $story_recall_repetitions_score;

	
	//	Non-Age adjusted scorings (assume 60-69 years old)
	$age_range = "60_69";
	
	$scores["immediate_memory_index_score_60_69"] = $db->pselectOne("SELECT score FROM immediate_memory_index_scores_$age_range where list_learning_ts ='" . $scores['list_learning_score'] . "' AND story_memory_ts ='". $scores['story_memory_score'] . "'",null);
	$scores["visuospatial_constructional_index_score_60_69"] =  $db->pselectOne("SELECT score FROM visuospatial_constructional_index_scores_$age_range where figure_copy_ts ='" . $scores['figure_copy_score'] . "' AND line_orientation_ts ='". $scores['line_orientation_score'] . "'",null);
	$scores["language_index_score_60_69"]  = $db->pselectOne("SELECT score FROM language_index_scores_$age_range where picture_naming_ts ='" . $scores['picture_naming_score'] . "' AND semantic_fluency_ts ='". $semantic_fluency_score . "'",null);
	$scores["attention_index_score_60_69"]  = $db->pselectOne("SELECT score FROM attention_index_scores_$age_range where digit_span_ts ='" . $scores["digit_span_score"] . "' AND coding_ts ='". $coding_score . "'",null);
	$scores["delayed_memory_index_score_60_69"]  = $db->pselectOne("SELECT score FROM delayed_memory_index_scores_$age_range where list_recognition_ts ='" . $scores['list_recognition_score'] . "' AND sum_of_list_story_figure_ts =". $list_story_figure,null);
	
	// statistical significance scores
	$scores["ImmMem_VisuospConstr_stat_sig_60_69"] = $db->pselectOne("SELECT imm_vis_con from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["ImmMem_Attention_stat_sig_60_69"] = $db->pselectOne("SELECT imm_attn from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["ImmMem_Language_stat_sig_60_69"] = $db->pselectOne("SELECT imm_lang from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["ImmMem_DelayedMem_stat_sig_60_69"] = $db->pselectOne("SELECT imm_del_mem from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["ImmMem_TotalScale_stat_sig_60_69"] = $db->pselectOne("SELECT imm_total_scale from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["VisuospConstr_Attention_stat_sig_60_69"] = $db->pselectOne("SELECT vis_con_attn from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["VisuospConstr_Language_stat_sig_60_69"] = $db->pselectOne("SELECT vis_con_lang from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["VisuospConstr_DelayedMem_stat_sig_60_69"] = $db->pselectOne("SELECT vis_con_del_mem from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["VisuospConstr_TotalScale_stat_sig_60_69"] = $db->pselectOne("SELECT vis_con_total_scale from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["Attention_Lang_stat_sig_60_69"] = $db->pselectOne("SELECT att_lang from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["Attention_DelayedMem_stat_sig_60_69"] = $db->pselectOne("SELECT att_del_mem from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["Attention_TotalScale_stat_sig_60_69"] = $db->pselectOne("SELECT att_total_scale from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["Language_DelayedMem_stat_sig_60_69"] = $db->pselectOne("SELECT lan_del_mem from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["Language_TotalScale_stat_sig_60_69"] = $db->pselectOne("SELECT lan_total_scale from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	$scores["DelayedMem_TotalScale_stat_sig_60_69"] = $db->pselectOne("SELECT del_mem_total_scale from differences_statistical_significance_$age_range where level_of_significance = 0.05",null);
	
	if(!empty($scores["immediate_memory_index_score_60_69"]) && !empty($scores["visuospatial_constructional_index_score_60_69"]))
		$scores["ImmMem_VisuospConstr_difference_60_69"] = $scores["immediate_memory_index_score_60_69"]- $scores["visuospatial_constructional_index_score_60_69"];
	if(!empty($scores["immediate_memory_index_score_60_69"]) && !empty($scores["attention_index_score_60_69"]))
		$scores["ImmMem_Attention_difference_60_69"] = $scores["immediate_memory_index_score_60_69"] - $scores["attention_index_score_60_69"];
	if(!empty($scores["immediate_memory_index_score_60_69"]) && !empty($scores["language_index_score_60_69"]))
		$scores["ImmMem_Language_difference_60_69"] = $scores["immediate_memory_index_score_60_69"] - $scores["language_index_score_60_69"];
	if(!empty($scores["immediate_memory_index_score_60_69"]) && !empty($scores["delayed_memory_index_score_60_69"]))
		$scores["ImmMem_DelayedMem_difference_60_69"] = $scores["immediate_memory_index_score_60_69"] - $scores["delayed_memory_index_score_60_69"];
	
	if(!empty($scores["visuospatial_constructional_index_score_60_69"]) && !empty($scores["attention_index_score_60_69"]))
		$scores["VisuospConstr_Attention_difference_60_69"] = $scores["visuospatial_constructional_index_score_60_69"] - $scores["attention_index_score_60_69"];
	if(!empty($scores["visuospatial_constructional_index_score_60_69"]) && !empty($scores["language_index_score_60_69"]))
		$scores["VisuospConstr_Language_difference_60_69"] = $scores["visuospatial_constructional_index_score_60_69"] - $scores["language_index_score_60_69"];
	if(!empty($scores["visuospatial_constructional_index_score_60_69"]) && !empty($scores["delayed_memory_index_score_60_69"]))
		$scores["VisuospConstr_DelayedMem_difference_60_69"] = $scores["visuospatial_constructional_index_score_60_69"] - $scores["delayed_memory_index_score_60_69"];
	
	if(!empty($scores["attention_index_score_60_69"]) && !empty($scores["language_index_score_60_69"]))
		$scores["Attention_Lang_difference_60_69"] = $scores["attention_index_score_60_69"] - $scores["language_index_score_60_69"];
	if(!empty($scores["attention_index_score_60_69"]) && !empty($scores["delayed_memory_index_score_60_69"]))
		$scores["Attention_DelayedMem_difference_60_69"] = $scores["attention_index_score_60_69"] - $scores["delayed_memory_index_score_60_69"];
	
	if(!empty($scores["language_index_score_60_69"]) && !empty($scores["delayed_memory_index_score_60_69"]))
		$scores["Language_DelayedMem_difference_60_69"] = $scores["language_index_score_60_69"] - $scores["delayed_memory_index_score_60_69"];
	
	//Total scale scores
	if(!empty($scores["language_index_score_60_69"]) && !empty($scores["immediate_memory_index_score_60_69"]) && !empty($scores["visuospatial_constructional_index_score_60_69"]) && !empty($scores["attention_index_score_60_69"]) && !empty($scores["delayed_memory_index_score_60_69"])) {
		$sum_index_scores = $scores["immediate_memory_index_score_60_69"] + $scores["visuospatial_constructional_index_score_60_69"] + $scores["attention_index_score_60_69"] + $scores["language_index_score_60_69"] + $scores["delayed_memory_index_score_60_69"];
	
		$sum_index_scores_ranges = array(788,775,762,749,736,724,712,700,688,676,664,652,640,637,633,629,625,622,620,618,616,614,613,611,609,607,605,603,601,599,597,594,592,589,587,584,581,577,574,571,567,563,560,557,555,552,549,546,543,540,537,534,531,528,524,521,517,514,510,506,500,497,494,491,488,484,480,476,472,469,465,462,459,455,450,445,441,436,431,427,420,415,410,406,403,399,395,392,388,385,381,377,373,368,364,360,356,352,348,344,340,337,334,331,328,320,312,304,296,288,280,272,264,256,248,240,232,224,216,208,200,);
	
		for ($i=0; $i<sizeof($sum_index_scores_ranges); $i++) {
			if ($sum_index_scores >= $sum_index_scores_ranges[$i]) {
				$total_scale = $db->pselectOne("SELECT total_scale_of_index_scores from total_scale_index_score_equivalents where sum_of_index_scores=".$sum_index_scores_ranges[$i],null);
				break;
			}
		}
		$scores["total_scale_index_score_60_69"] = $total_scale;
	}
	
	
	//Total scale differences
	if(!empty($scores["immediate_memory_index_score_60_69"]))
		$scores["ImmMem_TotalScale_difference_60_69"] = $scores["immediate_memory_index_score_60_69"]- $total_scale;
	if(!empty($scores["visuospatial_constructional_index_score_60_69"]))
		$scores["VisuospConstr_TotalScale_difference_60_69"] = $scores["visuospatial_constructional_index_score_60_69"] - $total_scale;
	if(!empty($scores["attention_index_score_60_69"]))
		$scores["Attention_TotalScale_difference_60_69"] = $scores["attention_index_score_60_69"] - $total_scale;
	if(!empty($scores["language_index_score_60_69"]))
		$scores["Language_TotalScale_difference_60_69"] = $scores["language_index_score_60_69"] - $total_scale;
	if(!empty($scores["delayed_memory_index_score_60_69"]))
		$scores["DelayedMem_TotalScale_difference_60_69"] = $scores["delayed_memory_index_score_60_69"] - $total_scale;
	
	
	//Freq difference standardization sample
	$freq_diff_scores = array("ImmMem_VisuospConstr", "ImmMem_Attention", "ImmMem_Language" , "ImmMem_DelayedMem", "ImmMem_TotalScale", "VisuospConstr_Attention", "VisuospConstr_Language", "VisuospConstr_DelayedMem", "VisuospConstr_TotalScale", "Attention_Lang", "Attention_DelayedMem", "Attention_TotalScale", "Language_DelayedMem", "Language_TotalScale", "DelayedMem_TotalScale");
	$stand_sample_scores = array("imm_vs_vis_con", "imm_vs_attn", "imm_vs_lang", "imm_vs_del_mem", "imm_vs_total_score", "vis_con_vs_attn", "vis_con_vs_lang", "vis_con_vs_del_mem", "vis_con_vs_total_score", "att_vs_lang", "att_vs_del_mem", "att_vs_total_score", "lan_vs_del_mem", "lan_vs_total_score", "del_mem_vs_total_score");
	
	//'$index' to include double array'd foreach loop
	foreach($freq_diff_scores as $index=>$freq_diff_score) {
		$discrepancy = abs($scores[$freq_diff_score."_difference"."_60_69"]);
		//foreach($stand_sample_scores as $stand_sample_score) {
		if ($discrepancy <= '40') {
			$scores[$freq_diff_score."_freq_diff_stand_sample"."_60_69"] = $db->pselectOne("SELECT $stand_sample_scores[$index] from freq_diff_standardization_sample where discrepancy =:disc", array(':disc'=>$discrepancy));
		} else {
			$scores[$freq_diff_score."_freq_diff_stand_sample"."_60_69"] = $db->pselectOne("SELECT $stand_sample_scores[$index] from freq_diff_standardization_sample where discrepancy =40",null);
		}
		//}
	
	}
	
	
        // save scores
        $resultScores = $db->update($this->table, $scores, array("CommentID"=>$this->getCommentID()));
        if($db->isError($resultScores)) {
            return PEAR::raiseError("Could not save total score: ". $resultScores->getMessage());
        }
    }


    function nextPage()
    {
        $db =& Database::singleton();
        $record = $db->select("SELECT subtest_name from instrument_subtests where test_name like '%$this->testName%'");
        $thisPage = substr($_REQUEST['subtest'], -1);
        $nextPage = $thisPage + 1;
        $size = sizeof($record);

        if ($thisPage < $size)
        {
            $url = "main.php?test_name=".$this->testName."&candID=".$_REQUEST['candID']."&sessionID=".$_REQUEST['sessionID']."&commentID=".$this->commentID."&subtest=".$this->testName."_page".$nextPage;
            $this->form->addElement("link", null, "", $url, $this->indent . $this->indent . $this->indent . $this->indent .$this->indent .$this->indent .$this->indent . "Next Page (is this page saved?)");
        }
    }

}
?>
