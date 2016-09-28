<?php

class NDB_BVL_Instrument_ecog extends NDB_BVL_Instrument
{
    var $ValidityEnabled = false;
    var $ValidityRequired = false;

    var $scoreLabels = array(
     "memory_sub_score",
     "language_sub_score",
     "visuospatial_sub_score",
     "planning_sub_score",
     "organization_sub_score",
     "attention_sub_score",
     "total_score",
    );

    var $questions_english = array(
     "remember_shopping"=>"1. Remembering a few shopping items without a list.",
     "remember_recently"=>"2. Remembering things that happened recently (such as recent outings, events in the news).",
     "recall_conversations"=>"3. Recalling conversations a few days later.",
     "remember_objects"=>"4. Remembering where she/he has placed objects.",
     "repeat_stories_questions"=>"5. Repeating stories and/or questions.",
     "remember_date"=>"6. Remembering the current date or day of the week.",
     "remember_told_someone"=>"7. Remembering he/she has already told someone something.",
     "remember_appointments"=>"8. Remembering appointments, meetings, or engagements.",
     "verbally_instructions"=>"9. Verbally giving instructions to others.",
     "follow_story"=>"10. Following a story in a book.",
     "understand_point"=>"11. Understanding the point of what other people are trying to say.",
     "describe_program"=>"12. Describing a program he/she has watched on TV.",
     "understand_directions"=>"13. Understanding spoken directions or instructions.",
     "forget_objects"=>"14. Forgetting the names of objects.",
     "find_words"=>"15. Finding the right words to use in a conversation.",
     "remember_meaning_words"=>"16. Remembering the meaning of common words.",
     "communicate_thoughts"=>"17. Communicating thoughts in a conversation.",
     "follow_map"=>"18. Following a map to find a new location.",
     "read_map_driving"=>"19. Reading a map and helping with directions when someone else is driving.",
     "find_car"=>"20. Finding his/her car in a parking lot.",
     "find_way_back_spot"=>"21. Finding the way back to a meeting spot in the shopping mall or other location.",
     "find_neighborhood"=>"22. Finding his/her way around a familiar neighborhood.",
     "find_store"=>"23. Finding his/her way around a familiar store.",
     "find_house"=>"24. Finding his/her way around a house visited many times.",
     "plan_stops"=>"25. Planning the sequence of stops on a shopping trip.",
     "anticipate_weather"=>"26. The ability to anticipate weather changes and plan accordingly.",
     "develop_schedule"=>"27. Developing a schedule in advance of anticipated events.",
     "think_ahead"=>"28. Thinking ahead.",
     "think_through"=>"29. Thinking things through before acting.",
     "keep_space_organized"=>"30. Keeping living and work space organized.",
     "balance_checkbook"=>"31. Balancing the checkbook without error.",
     "keep_financial"=>"32. Keeping financial records organized.",
     "prioritize_tasks"=>"33. Prioritizing tasks by importance.",
     "use_strategy_medication"=>"34. Using an organized strategy to manage a medication schedule.",
     "keep_mail_papers"=>"35. Keeping mail and papers organized.",
     "ability_two_things"=>"36. The ability to do two things at once.",
     "return_task_interrupted"=>"37. Returning to a task after being interrupted.",
     "ability_concentrate"=>"38. The ability to concentrate on a task without being distracted by external things in the environment.",
     "cook_work_talk"=>"39. Cooking or working and talking at the same time.",
     "remember_people"=>"40. To remember names and faces of new people I meet.",
    );

    var $questions_french = array(
     "remember_shopping"=>"1. Se souvenir de quelques articles à acheter.",
     "remember_recently"=>"2. Se souvenir d'évènements qui ont eu lieu récemment (sorties, évènements aux nouvelles)",
     "recall_conversations"=>"3. Se rappeler de conversations quelques jours après qu'elles aient eu lieu.",
     "remember_objects"=>"4. Se souvenir où vous avez placé des objets.",
     "repeat_stories_questions"=>"5. Répéter des histoires ou des questions.",
     "remember_date"=>"6. Se souvenir de la date d'aujourd'hui ou du jour de la semaine.",
     "remember_told_someone"=>"7. Se souvenir d'avoir déjà dit quelque chose à quelqu'un.",
     "remember_appointments"=>"8. Se souvenir de rendez-vous, rencontres ou engagements.",
     "verbally_instructions"=>"9. Donner des instructions aux autres verbalement.",
     "follow_story"=>"10. Suivre le fil de l'histoire dans un livre.",
     "understand_point"=>"11. Comprendre ce que les autres essaient de vous dire.",
     "describe_program"=>"12. Décrire une émission de télévision que vous avez regardé.",
     "understand_directions"=>"13. Comprendre des directives ou instructions verbales.",
     "forget_objects"=>"14. Se souvenir des noms d'objets.",
     "find_words"=>"15. Trouver les mots justes à utiliser dans une conversation.",
     "remember_meaning_words"=>"16. Se souvenir du sens de mots courants.",
     "communicate_thoughts"=>"17. Communiquer vos pensées dans une conversation.",
     "follow_map"=>"18. Suivre une carte pour trouver un endroit inconnu.",
     "read_map_driving"=>"19. Lire une carte et guider une autre personne qui conduit.",
     "find_car"=>"20. Retrouver votre voiture dans le stationnement.",
     "find_way_back_spot"=>"21. Retrouver votre chemin jusqu'à un point de rencontre dans un centre commercial ou tout autre endroit.",
     "find_neighborhood"=>"22. Réussir à s'orienter dans le quartier familier.",
     "find_store"=>"23. Trouver votre chemin dans un magasin familier",
     "find_house"=>"24. Trouver votre chemin dans une maison familère.",
     "plan_stops"=>"25. Planifier les différents endroits où arrêter en allant faire des courses.",
     "anticipate_weather"=>"26. Anticiper les changements de météo possible et prévoir en conséquence.",
     "develop_schedule"=>"27. Élaborer un horaire en avance en fonction d'évènements à venir.",
     "think_ahead"=>"28. Réfléchir à l'avance.",
     "think_through"=>"29. Bien réfléchir avant d'agir.",
     "keep_space_organized"=>"30. Ranger les espaces de vie et de travail.",
     "balance_checkbook"=>"31. Tenir ses comptes quotidiens sans commettre d'erreur (Équilibrer votre livret de banque sans erreur).",
     "keep_financial"=>"32. Gérer ses finances..",
     "prioritize_tasks"=>"33. Gérer les priorités entre les différentes tâches.",
     "use_strategy_medication"=>"34. Utiliser une stratégie pour bien prendre sa médication.",
     "keep_mail_papers"=>"35. Classer le courrier et les papiers.",
     "ability_two_things"=>"36. Être capable de faire deux choses en même temps.",
     "return_task_interrupted"=>"37. Retourner à une tâche après avoir été interrompu.",
     "ability_concentrate"=>"38. Se concentrer sur une tâche sans être distrait par les évènements de l'environnement extérieur.",
     "cook_work_talk"=>"39. Cuisiner ou travailler et parler en même temps.",
     "remember_people"=>"40. Se souvenir des noms et visages des gens que vous avez rencontrés.",
    );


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
        $this->testName = "ecog";           // test_names.Test_name
        $this->table = 'ecog';              // name of database table corresponding to instrument
        // data keyed by commentID
        $this->commentID = $commentID;

        //The array of dates/timestamps to convert to database dates/timestamps
        //Any HTML_Quickform date elements must be listed here
        $this->dateTimeFields=array("Date_taken");

        //The array of selects with multiple answers allowed
        //Any HTML_Quickform multiple selects must be listed here
        $this->_selectMultipleElements = array();

        // required fields for data entry completion status
        $this->_requiredElements = array('Examiner','test_language');
        $this->_doubleDataEntryDiffIgnoreColumns = array('CommentID', 'Testdate', 'general_comments'); 

        $this->localDefaults = array_merge($this->localDefaults, array("index_score_header"=>"<b>Index Score</b>", "percentile_score_header"=>"<b>Percentile Score</b>"));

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
        if(ereg("ecog(_page[0-9]+)",$this->page,$matches)){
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
        $this->form->addElement('header', 'instrument_title', "Everyday Cognition (ECog)");

        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        // automatically adds examiner & date of administration
        $this->_addMetadataFields();

        $this->form->addElement("static", null, "</br>");

        $this->form->addElement('static', 'memory_sub_score', "Questions 1 to 8 Memory Subscore");
        $this->form->addElement('static', 'language_sub_score', "Questions 9 to 17 Language Subscore");
        $this->form->addElement('static', 'visuospatial_sub_score', "Questions 18 to 25 Visuospatial Subscore");
        $this->form->addElement('static', 'planning_sub_score', "Questions 26 to 30 Planning Subscore");
        $this->form->addElement('static', 'organization_sub_score', "Questions 31 to 35 Organization Subscore");
        $this->form->addElement('static', 'attention_sub_score', "Questions 36 to 39 Attention Subscore");
        $this->form->addElement('static', 'total_score', "Questions 1 to 39 Total Score");

    }

    function _page1(){

        $this->form->addElement('header', 'instrument_title', "Everyday Cognition (ECog)");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("static", null, "</br>");
        $this->form->addElement("select", "test_language", "Which language is this test administered in?", array(null=>"", "english"=>"English", "french"=>"French")); 
        $this->form->addElement('static', null, "</br>");

    }


    function _page2(){

        $this->form->addElement('header', 'instrument_title', "Everyday Cognition (ECog)");
        $this->form->addElement('static', null, "</br>");

        $db =& Database::singleton();
        $language = $db->pselectOne("SELECT test_language FROM ecog where CommentID=:cid", array('cid'=>$this->commentID));
        $yesNo = array(null=>'','yes'=>'Yes','no'=>'No','not_answered'=>'Not Answered');
        $yesNoWorried = array(null=>'','no'=>'No','yes_no_worried'=>'Yes, but I am not worried about it','yes_worried'=>'Yes, and I am worried about it (SCI)','not_answered'=>'Not Answered');
        $concerned = array(null=>'','alzheimer_family'=>'The history/antecedent of Alzheimer in your family','changes_abnormal'=>'You think the changes in your memory are abnormal','both'=>'a and b','not_answered'=>'Not Answered');
        $betterSameWorse = array(null=>'','better'=>'Better','about_same'=>'About the same','bit_worse'=>'A bit worse','much_worse'=>'Much worse','not_answered'=>'Not Answered');
        $betterWorseDontknow = array(null=>'','better_no_change'=>'Better or no change','occassionally_worse'=>'Occasionally worse','consistently_little_worse'=>'Consistently a little worse','consistently_much_worse'=>'Consistently much worse','dont_know'=>"I don't know",'not_answered'=>'Not Answered');

        $yesNo_french = array(null=>'','yes'=>'Oui','no'=>'Non','not_answered'=>'Not Answered');
        $yesNoWorried_french = array(null=>'','no'=>'Non','yes_no_worried'=>'Oui, mais ça ne me préoccupe pas','yes_worried'=>'Oui et ça me préoccupe (SCI)','not_answered'=>'Not Answered');
        $concerned_french = array(null=>'','alzheimer_family'=>"vous avez un antécédent familial de maladie d'Alzheimer",'changes_abnormal'=>'vous éprouvez un changement au niveau de la mémoire que vous considéré comme anormal','both'=>'a et b','not_answered'=>'Not Answered');
        $betterSameWorse_french = array(null=>'','better'=>'Meilleure','about_same'=>'Similaire','bit_worse'=>'Un peu moins bonne','much_worse'=>'Beaucoup moins bonne','not_answered'=>'Not Answered');
        $betterWorseDontknow_french = array(null=>'','better_no_change'=>'Meilleure ou identique','occassionally_worse'=>"Questionnable/moins bonne à l'occasion",'consistently_little_worse'=>'Toujours un peu moins bonne','consistently_much_worse'=>'Toujours vraiment moins bonne','dont_know'=>"Je ne sais pas",'not_answered'=>'Not Answered');

        if ($language == 'english') {

            $this->form->addElement('select', "mem_becoming_worse", "1. Do you think your memory is becoming worse?", $yesNoWorried);
            $this->form->addElement('static', null, "If participant answered Yes and I am worried (SCI), then ask these 2 questions:");
            $this->form->addElement('select', "mem_becoming_worse_concerned", $this->indent . "2. Are you concerned because:", $concerned);
            $this->form->addElement('select', "mem_becoming_worse_discuss", $this->indent . "3. Do you plan to discuss the memory changes with your doctor?", $yesNo);
            $this->XINRegisterRule("mem_becoming_worse_concerned", array("mem_becoming_worse{@}=={@}yes_worried"), "Required", "mem_becoming_worse_concerned");
            $this->XINRegisterRule("mem_becoming_worse_discuss", array("mem_becoming_worse{@}=={@}yes_worried"), "Required", "mem_becoming_worse_discuss");
            $this->form->addElement('select', "partner_worried", "4. Do you think your partner is worried about your memory?", $yesNo);
            $this->form->addElement('select', "other_people_memory", "5. Compared to other people your age, how do you feel about your memory?", $betterSameWorse);

            foreach ($this->questions_english as $key => $value) {
                $this->form->addElement('select', "{$key}", "{$value}", $betterWorseDontknow);
            }

            $this->form->addElement('select', "mem_20_comparison", "41. Compared to your memory abilities 20 years ago, how do you feel about your memory?", $betterSameWorse);

        } elseif ($language == 'french') {

            $this->form->addElement('select', "mem_becoming_worse", "1. Pensez-vous que votre mémoire est de moins en moins bonne?", $yesNoWorried_french);
            $this->form->addElement('static', null, "Si Oui et ça me préoccupe (SCI):");
            $this->form->addElement('select', "mem_becoming_worse_concerned", $this->indent . "2. Êtes-vous préoccupé parce que", $concerned_french);
            $this->form->addElement('select', "mem_becoming_worse_discuss", $this->indent . "3. Prévoyez vous discuter de ces changements avec votre médecin?", $yesNo_french);
            $this->XINRegisterRule("mem_becoming_worse_concerned", array("mem_becoming_worse{@}=={@}yes_worried"), "Required", "mem_becoming_worse_concerned");
            $this->XINRegisterRule("mem_becoming_worse_discuss", array("mem_becoming_worse{@}=={@}yes_worried"), "Required", "mem_becoming_worse_discuss");
            $this->form->addElement('select', "partner_worried", "4. Croyez-vous que votre partenaire est préoccupé par rapport à votre mémoire?", $yesNo_french);
            $this->form->addElement('select', "other_people_memory", "5. Comparativement aux personnes de votre âge, comment percevez-vous votre mémoire?", $betterSameWorse_french);

            foreach ($this->questions_french as $key => $value) {
                $this->form->addElement('select', "{$key}", "{$value}", $betterWorseDontknow_french);
            }

            $this->form->addElement('select', "mem_20_comparison", "41. Comparativement à vos habiletés de mémoire d'il y a 20 ans, comment percevez-vous votre mémoire présentement?", $betterSameWorse_french);

        } else {
            $this->form->addElement('static', null, "*****<b> Error: Please select a language on Page 1. *****</b>");

            $this->form->addElement('static', null, "<br>");

            $this->form->addElement('static', null, "<b>English version below for DQT purposes</b>");
            $this->form->addElement('select', "mem_becoming_worse", "1. Do you think your memory is becoming worse?", $yesNoWorried);
            $this->form->addElement('static', null, "If participant answered Yes and I am worried (SCI), then ask these 2 questions:");
            $this->form->addElement('select', "mem_becoming_worse_concerned", $this->indent . "2. Are you concerned because:", $concerned);
            $this->form->addElement('select', "mem_becoming_worse_discuss", $this->indent . "3. Do you plan to discuss the memory changes with your doctor?", $yesNo);
            $this->XINRegisterRule("mem_becoming_worse_concerned", array("mem_becoming_worse{@}=={@}yes_worried"), "Required", "mem_becoming_worse_concerned");
            $this->XINRegisterRule("mem_becoming_worse_discuss", array("mem_becoming_worse{@}=={@}yes_worried"), "Required", "mem_becoming_worse_discuss");
            $this->form->addElement('select', "partner_worried", "4. Do you think your partner is worried about your memory?", $yesNo);
            $this->form->addElement('select', "other_people_memory", "5. Compared to other people your age, how do you feel about your memory?", $betterSameWorse);

            foreach ($this->questions_english as $key => $value) {
                $this->form->addElement('select', "{$key}", "{$value}", $betterWorseDontknow);
            } 

            $this->form->addElement('select', "mem_20_comparison", "41. Compared to your memory abilities 20 years ago, how do you feel about your memory?", $betterSameWorse);

        }

        $this->form->addElement("textarea", "general_comments", "Comments:", array('cols'=>25, 'rows'=>4));
        $this->XINRegisterRule("general_comments", array("general_comments{@}=={@}NEVER_REQUIRED"));

    }


    function score()
    {

//        if($this->_determineDataEntryCompletionStatus() == "Incomplete") 
//		return;

        //null scores
                $this->_nullScores($this->scoreLabels);

        //get the saved scores
        $db =& Database::singleton();
        if(PEAR::isError($db)) {
            return PEAR::raiseError ("Could not connect to database".$db->getMessage());
        }


        $memory_questions_count = 8;
        $memory = $db->pselectRow("SELECT remember_shopping,remember_recently,recall_conversations,remember_objects,repeat_stories_questions,remember_date,remember_told_someone,remember_appointments FROM ecog where CommentID=:cid", array('cid'=>$this->commentID));        
        foreach ($memory as $key => $value) {
            if ($value == 'better_no_change') {
                $scores['memory_sub_score'] = $scores['memory_sub_score'] + 1;
            } elseif ($value == 'occassionally_worse') {
                $scores['memory_sub_score'] = $scores['memory_sub_score'] + 2;
            } elseif ($value == 'consistently_little_worse') {
                $scores['memory_sub_score'] = $scores['memory_sub_score'] + 3;
            } elseif ($value == 'consistently_much_worse') {
                $scores['memory_sub_score'] = $scores['memory_sub_score'] + 4;
            } elseif ($value == 'dont_know') {
                $memory_questions_count = $memory_questions_count - 1;
            }
        }

        $language_questions_count = 9;
        $language = $db->pselectRow("SELECT verbally_instructions,follow_story,understand_point,describe_program,understand_directions,forget_objects,find_words,remember_meaning_words,communicate_thoughts FROM ecog where CommentID=:cid", array('cid'=>$this->commentID));
        foreach ($language as $key => $value) {
            if ($value == 'better_no_change') {
                $scores['language_sub_score'] = $scores['language_sub_score'] + 1;
            } elseif ($value == 'occassionally_worse') {
                $scores['language_sub_score'] = $scores['language_sub_score'] + 2;
            } elseif ($value == 'consistently_little_worse') {
                $scores['language_sub_score'] = $scores['language_sub_score'] + 3;
            } elseif ($value == 'consistently_much_worse') {
                $scores['language_sub_score'] = $scores['language_sub_score'] + 4;
            } elseif ($value == 'dont_know') {
                $language_questions_count = $language_questions_count - 1;
            }
        }

        $visuospatial_questions_count = 8;
        $visuospatial = $db->pselectRow("SELECT follow_map,read_map_driving,find_car,find_way_back_spot,find_neighborhood,find_store,find_house,plan_stops FROM ecog where CommentID=:cid", array('cid'=>$this->commentID));
        foreach ($visuospatial as $key => $value) {
            if ($value == 'better_no_change') {
                $scores['visuospatial_sub_score'] = $scores['visuospatial_sub_score'] + 1;
            } elseif ($value == 'occassionally_worse') {
                $scores['visuospatial_sub_score'] = $scores['visuospatial_sub_score'] + 2;
            } elseif ($value == 'consistently_little_worse') {
                $scores['visuospatial_sub_score'] = $scores['visuospatial_sub_score'] + 3;
            } elseif ($value == 'consistently_much_worse') {
                $scores['visuospatial_sub_score'] = $scores['visuospatial_sub_score'] + 4;
            } elseif ($value == 'dont_know') {
                $visuospatial_questions_count = $visuospatial_questions_count - 1;
            }
        }

        $planning_questions_count = 5;
        $planning = $db->pselectRow("SELECT anticipate_weather,develop_schedule,think_ahead,think_through,keep_space_organized FROM ecog where CommentID=:cid", array('cid'=>$this->commentID));
        foreach ($planning as $key => $value) {
            if ($value == 'better_no_change') {
                $scores['planning_sub_score'] = $scores['planning_sub_score'] + 1;
            } elseif ($value == 'occassionally_worse') {
                $scores['planning_sub_score'] = $scores['planning_sub_score'] + 2;
            } elseif ($value == 'consistently_little_worse') {
                $scores['planning_sub_score'] = $scores['planning_sub_score'] + 3;
            } elseif ($value == 'consistently_much_worse') {
                $scores['planning_sub_score'] = $scores['planning_sub_score'] + 4;
            } elseif ($value == 'dont_know') {
                $planning_questions_count = $planning_questions_count - 1;
            }
        }

        $organization_questions_count = 5;
        $organization = $db->pselectRow("SELECT balance_checkbook,keep_financial,prioritize_tasks,use_strategy_medication,keep_mail_papers FROM ecog where CommentID=:cid", array('cid'=>$this->commentID));
        foreach ($organization as $key => $value) {
            if ($value == 'better_no_change') {
                $scores['organization_sub_score'] = $scores['organization_sub_score'] + 1;
            } elseif ($value == 'occassionally_worse') {
                $scores['organization_sub_score'] = $scores['organization_sub_score'] + 2;
            } elseif ($value == 'consistently_little_worse') {
                $scores['organization_sub_score'] = $scores['organization_sub_score'] + 3;
            } elseif ($value == 'consistently_much_worse') {
                $scores['organization_sub_score'] = $scores['organization_sub_score'] + 4;
            } elseif ($value == 'dont_know') {
                $organization_questions_count = $organization_questions_count - 1;
            }
        }

        $attention_questions_count = 4;
        $attention = $db->pselectRow("SELECT ability_two_things,return_task_interrupted,ability_concentrate,cook_work_talk FROM ecog where CommentID=:cid", array('cid'=>$this->commentID));
        foreach ($attention as $key => $value) {
            if ($value == 'better_no_change') {
                $scores['attention_sub_score'] = $scores['attention_sub_score'] + 1;
            } elseif ($value == 'occassionally_worse') {
                $scores['attention_sub_score'] = $scores['attention_sub_score'] + 2;
            } elseif ($value == 'consistently_little_worse') {
                $scores['attention_sub_score'] = $scores['attention_sub_score'] + 3;
            } elseif ($value == 'consistently_much_worse') {
                $scores['attention_sub_score'] = $scores['attention_sub_score'] + 4;
            } elseif ($value == 'dont_know') {
                $attention_questions_count = $attention_questions_count - 1;
            }
        }

        $scores['total_score'] = ($scores['memory_sub_score'] + $scores['language_sub_score'] + $scores['visuospatial_sub_score'] + $scores['planning_sub_score'] + $scores['organization_sub_score'] + $scores['attention_sub_score']) / ($memory_questions_count + $language_questions_count + $visuospatial_questions_count + $planning_questions_count + $organization_questions_count + $attention_questions_count);
        $scores['memory_sub_score'] = $scores['memory_sub_score'] / $memory_questions_count;
        $scores['language_sub_score'] = $scores['language_sub_score'] / $language_questions_count;
        $scores['visuospatial_sub_score'] = $scores['visuospatial_sub_score'] / $visuospatial_questions_count;
        $scores['planning_sub_score'] = $scores['planning_sub_score'] / $planning_questions_count;
        $scores['organization_sub_score'] = $scores['organization_sub_score'] / $organization_questions_count;
        $scores['attention_sub_score'] = $scores['attention_sub_score'] / $attention_questions_count;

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
