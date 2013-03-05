
{literal}
<!-- jQuery CSV parser plugin, which handles escaping/quotes -->
<script type="text/javascript" src="js/jquery/jquery.csv.js"></script>
<!-- highcharts graphing library -->
<script type="text/javascript" src="js/jquery/Highcharts/js/highcharts.src.js"></script>
<script type="text/javascript" src="js/jquery/LorisGraph.js"></script>

<script language="javascript" type="text/javascript">
var graph;
function changeFieldOptions(axis) {
    dropdown = document.getElementById("field" + axis);
    instrument = document.getElementById("instrument" + axis);
    dropdown.options.length = 0;
    $.get("GetScoreLabels.php?instrument=" + instrument.value, function(data) {
        options = data.split("\n");
        dropdown.options.length = 0;
        for(i = 0; i < options.length; i++) {
            if(options[i] != '') {
                dropdown.options[i] = new Option(options[i], options[i]);
            }
        }
        jQuery('#field' + axis).change();
    });
}
/*
function changeFieldOptions(axis) {
    dropdown = document.getElementById("field" + axis);
    instrument = document.getElementById("instrument2" + axis);
    dropdown.options.length = 0;
    $.get("GetScoreLabels.php?instrument=" + instrument2.value, function(data) {
        options = data.split("\n");
        dropdown.options.length = 0;
        for(i = 0; i < options.length; i++) {
            if(options[i] != '') {
                dropdown.options[i] = new Option(options[i], options[i]);
            }
        }
        jQuery('#field' + axis).change();
    });
}*/

/*function updateGraph() {
    // Trigger the jQuery.change() closure created in CreateScatterplot by faking an administration change
    // (even if it's a different field that changed, it doesn't matter.
    jQuery("#Administration").change();
}*/
function CreateScatterplot() {
    var GetCSVUrl = function() {
        return 'GetCSV.php?InstrumentY=' + jQuery("#instrumenty").val() +
            '&InstrumentX=' + jQuery("#instrumentx").val() +
            '&FieldY=' + jQuery("#fieldy").val() + 
            '&FieldX=' + jQuery("#fieldx").val() + 
            '&Administration=' + jQuery('#Administration').val() +
            '&Visit_label=' + jQuery('#Visit_label').val() +
            '&site=' + jQuery('#GraphSite').val();
    };
    graph = new ACES_Scatterplot();
    graph.CSVUrl = GetCSVUrl();
    graph.CSVExtraFields = ['candID', 'sessionID', 'commentID']
    graph.RenderChart();
    FormatLink = function(url, val, extras) {
        full_url = 'main.php?test_name=' + url;
        if(extras) {
            for(exval in extras) {
                if(exval != 'x' && exval != 'y' && exval != 'name') {
                    full_url += '&' + exval + '=' + extras[exval];
                }
            }
        }
        base = '<a href="' + full_url + '">' + val + '</a><br />';
        return base;
    }
    graph.XFormat = function(val, pt) { return FormatLink(jQuery("#instrumenty").val(), jQuery("#fieldx").val() + ':' + val, pt.config); };
    graph.YFormat = function(val, pt) { return FormatLink(jQuery("#instrumenty").val(), jQuery("#fieldy").val() + ':' + val, pt.config); };
    jQuery("#fieldx").change(function() {
        graph.CSVUrl = GetCSVUrl();
        graph.UpdateXField($(this).val());
        graph.RenderChart();
    });
    jQuery("#fieldy").change(function() {
        graph.CSVUrl = GetCSVUrl();
        graph.UpdateYField($(this).val());
        graph.RenderChart();
    });
    jQuery("#Administration").change(function() {
        graph.CSVUrl = GetCSVUrl();
        graph.RenderChart();
    });
    jQuery("#GraphSite").change(function() {
        graph.CSVUrl = GetCSVUrl();
        graph.RenderChart();
    });
    jQuery("#Visit_label").change(function() {
        graph.CSVUrl = GetCSVUrl();
        graph.RenderChart();
    });
}

  $(document).ready(function() {
    $(".tabs").tabs();
    changeFieldOptions('y');
    changeFieldOptions('x');

    CreateScatterplot();
  });

</script>
{/literal}

<div class="tabs">
    <h1>Available Statistics</h1>
    <ul>
        <li><a href="#general">General Description</a></li>
        <li><a href="#demographics">Demographic Statistics</a></li>
        <li><a href="#data_entry">Behavioural Statistics</a></li>
        <li><a href="#mri">MRI Statistics</a></li>
        <li><a href="#scatter">Scatterplots</a></li>
    </ul>

    <div id="general">
        <h2 class="statsH2"></br>Welcome to the statistics page.</h2>
        <p class="statsParagraph"> This will display all of the statistics related to data acquisition, data processing and data entry as it relates to both the behavioural and imaging parts of this project. This is a work in progress, and as such more statistics will appear with time. Please feel free to contact us with feedback and suggestions.</p>
        <p>The demographics tab currently includes statistics about the number of candidates registered in each cohort and provides statistics by site and gender. In the drop-down menu, you are also able to view per instrument the number of complete and incomplete instruments per site, timepoint, and cohort.</p>
        <p>The behavioural tab currently includes statistics on the number of candidates who have completed each instrument per site and timepoint. The number of instruments for which data entry hasn't commenced is also displayed. This is a great tool for completing data entry. The same statistics are also available for double data entry.
        <p>The MRI statistics tab currently displays the number of scans per site. For T1 scans based on the MRI parameter form entries, there is a breakdown of scans per site, cohort and timepoint. There is also a table depicting common issues that need to be dealt with regarding incomplete MRI parameter forms, scans not transferred properly, or missing scan archives.</p>
    </div>

    <div id="demographics">
        <h2 class="statsH2">General statistics{if $CurrentSite} for {$CurrentSite.Name}{/if}</h2>
        <form action="#demographics">
            {html_options options=$Sites name="site" selected=$CurrentSite.ID}
            <input type="hidden" name="test_name" value="statistics" />
            <input type="submit" />
        </form>
        <table class="data generalStats">
        <thead>
            <tr>
                <th></th>
                <!--<th>Undefined Yet</th> -->
                {foreach from=$Subprojects item=name key=proj}
                    <th>{$name}</th>
                {/foreach}
                <th colspan="4" class="data">Total</th>
            </tr>
        </thead>
        <tbody>
            <tr>
            <tr>
                <td colspan="5"></td>
                {foreach from=$Subprojects item=proj key=keyid}
                <!--<td>{$registered[$keyid].visit}</td>-->
                {/foreach}
                <th>Pass</th>
                <th>In Progress</th>
                <th>Fail/Withdraw</th>
                <th>Total</th>
                </tr>
                <td>Registered candidates at EL</td>
                <td colspan="4"></td>

                <td class="total">{$registered.EL_pass}</td>
                <td class="total">{$registered.EL_progress}</td>
                <td class="total">{$registered.EL_fail}</td>
                <td class="total">{$registered.EL_total}</td>
            </tr>
            <tr>
                <td>Registered candidates at EN</td>
                <!--<td>{$registered[NULL].total}</td>-->
                {foreach from=$Subprojects item=proj key=keyid}
                <td>{$registered[$keyid].total}</td>
                {/foreach}
                <td colspan="4" class="total">{$registered.total}</td> <!--{if $registered.total-$Total_candidates neq 0} ({$registered.total-$Total_candidates} require DCC review){/if}</td>-->
            </tr>
            <tr>
                <td>Registered candidates with MRI session</td>
                {foreach from=$Subprojects item=proj key=keyid}
                <td>{$scanned[$keyid].complete}</td>
                {/foreach}
                <td colspan="4" class="total">{$scanned.complete}</td>
            </tr>
            <tr>
                <td>Registered candidates with LP session</td>
                {foreach from=$Subprojects item=proj key=keyid}
                <td>{$LP[$keyid].complete}</td>
                {/foreach}
                <td colspan="4" class="total">{$LP.complete}</td>
            </tr>
<!--        </tbody>
        </table>

        <table class="data generalStats">
        <thead>
            <tr>
                <th></th>
                <th>Undefined Yet</th>
                {foreach from=$Subprojects item=name key=proj}
                    <th>{$name}</th>
                {/foreach}
                <th colspan="4" class="data">Total</th>
                </th>
            </tr>
        </thead>
        <tbody>-->
            <tr>
                <td>Min age</td>
                <td colspan="4"></td>
                <td colspan="4" class="total">{$min_age}</td>
            </tr>
            <tr>
                <td>Max age</td>
                <td colspan="4"></td>
                <td colspan="4" class="total">{$max_age}</td>
            </tr>
            <tr>
                <td>Avg age</td>
                <td colspan="4"></td>
                <td colspan="4" class="total">{$avg_age}</td>
            </tr>
            <tr>
                <td>Anglophone particpants</td>
                <td colspan="4"></td>
                <td colspan="4" class="total">{$anglo}</td>
            </tr>
            <tr>
                <td>Francophone participants</td>
                <td colspan="4"></td>
                <td colspan="4" class="total">{$franco}</td>
            </tr>
            <tr>
                <td>Bilingual participants</td>
                <td colspan="4"></td>
                <td colspan="4" class="total">{$bilingual}</td>
            </tr>
            <tr>
                <td>Other</td>
                <td colspan="4"></td>
                <td colspan="4" class="total">{$other}</td>
            </tr>
        </tbody>
        </table>
</br>

        {$RecruitsTable}
</div>
<div id="data_entry">
<h2 class="statsH2">Data Entry Statistics:</h2>
<table class="data">
	<tr>
	<th></th>
    	{foreach from=$Centers item=center key=centername}
            <th colspan="3">{$center.LongName}</th>

	</tr>
	<tr>
	<th></th>
             <th>Forms Created</th>
            <th>Forms Completed</th>
             <th>% Completion</th>
	</tr>
	{/foreach}
<!--<tr>-->
        {foreach from=$Visits item=visit}
           <tr>
		<td>{$visit}</td>
		<td>{$behaviour[$center.ID][$visit].total|default:"0"}</td>
		<td>{$behaviour[$center.ID][$visit].complete|default:"0"}</td>
		<td>{$behaviour[$center.ID][$visit].percent|default:"0"}%</td>
           <!-- <th colspan="3">{$visit|upper}</th>-->
    	</tr>
         {/foreach}
    	</tr>
        <tr>
	<td class = "total">Total</td>
	<td class="total">{$behaviour[$center.ID].all.total|default:"0"}</td>
	<td class="total">{$behaviour[$center.ID].all.complete|default:"0"}</td>
	<td class="total">{$behaviour[$center.ID].all.percent|default:"0"}%</td>
	</tr>
        <tr>
	<td colspan="4"><a href='main.php?test_name=statistics_site&CenterID={$center.NumericID}'>Breakdown of statistics per visit, form, participant</a></td>
	</tr>
</tr>    
    <!-- </tr>-
         <tr>
            {foreach from=$Visits item=visit}
             <th>Completed</th>
             <th>Created</th>
             <th>% Completion</th>
            {/foreach}
             {* Total isn't in the visits array, so we need to manually add its header *}
             <th>Completed</th>
             <th>Created</th>
             <th>% Completion</th>
         {foreach from=$Centers item=center key=centername}
         <tr>
            <td>{$center.LongName}</td>
            {foreach from=$Visits item=visit}
                <td>{$behaviour[$center.ID][$visit].complete|default:"0"}</td>
                <td>{$behaviour[$center.ID][$visit].total|default:"0"}</td>
                <td>{$behaviour[$center.ID][$visit].percent|default:"0"}%</td>
            {/foreach}
            <td class="total">{$behaviour[$center.ID].all.complete|default:"0"}</td>
            <td class="total">{$behaviour[$center.ID].all.total|default:"0"}</td>
            <td class="total">{$behaviour[$center.ID].all.percent|default:"0"}%</td>
            <td> <a href='main.php?test_name=statistics_site&CenterID={$center.NumericID}'>Please Click Here</a></td>
         </tr>
         {/foreach}
          </tr>-->
</table>

  <!--      {$DataEntryTable}

        <form action="#dataEntry">
            {html_options options=$Sites name="site" selected=$CurrentSite.ID}
            <input type="hidden" name="site_name" value="statistics" />
            <input type="submit" />
        </form>-->

<h2 class="statsH2">Double Data Entry Statistics:</h2>
<table class="data">
       <tr>
        <th></th>
        {foreach from=$Centers item=center key=centername}
            <th colspan="3">{$center.LongName}</th>

        </tr>
        <tr>
        <th></th>
             <th>Forms Created</th>
            <th>Forms Completed</th>
             <th>% Completion</th>
        </tr>
        {/foreach}
<!--<tr>-->
        {foreach from=$Visits item=visit}
           <tr>
                <td>{$visit}</td>
                <td>{$dde[$center.ID][$visit].total|default:"0"}</td>
                <td>{$dde[$center.ID][$visit].complete|default:"0"}</td>
                <td>{$dde[$center.ID][$visit].percent|default:"0"}%</td>
           <!-- <th colspan="3">{$visit|upper}</th>-->
        </tr>
         {/foreach}
        </tr>
        <tr>
        <td class = "total">Total</td>
        <td class="total">{$dde[$center.ID].all.total|default:"0"}</td>
        <td class="total">{$dde[$center.ID].all.complete|default:"0"}</td>
        <td class="total">{$dde[$center.ID].all.percent|default:"0"}%</td>
        </tr>
        <tr>
        <td colspan="4"><a href='main.php?test_name=statistics_site&CenterID={$center.NumericID}'>Breakdown of statistics per visit, form, participant</a></td>
        </tr>
</tr>
<!--
    <tr>
        <th rowspan="2">Site</th>
        {foreach from=$Visits item=visit}
        <th colspan="3">{$visit|upper}</th>
        {/foreach}
        <th colspan="3">Total</th>
        <th rowspan="2">Per instrument stats</th>
    </tr>
<tr>
{foreach from=$Visits item=visit}
             <th>Completed</th>
             <th>Created</th>
             <th>% Completion</th>
            {/foreach}
             {* Total isn't in the visits array, so we need to manually add its header *}
             <th>Completed</th>
             <th>Created</th>
             <th>% Completion</th>
          </tr>
         {foreach from=$Centers item=center key=centername}
         <tr>
            <td>{$center.LongName}</td>
            {foreach from=$Visits item=visit}
                <td>{$dde[$center.ID][$visit].complete|default:"0"}</td>
                <td>{$dde[$center.ID][$visit].total|default:"0"}</td>
                <td>{$dde[$center.ID][$visit].percent|default:"0"}%</td>
            {/foreach}
                <td class="total">{$dde[$center.ID].all.complete|default:"0"}</td>
                <td class="total">{$dde[$center.ID].all.total|default:"0"}</td>
                <td class="total">{$dde[$center.ID].all.percent|default:"0"}%</td>
            <td> <a href='main.php?test_name=statistics_dd_site&CenterID={$center.NumericID}'>Please Click Here</a></td>
         </tr>
         {/foreach}
-->
      </table>
<br />
        {$InstrumentsTable}
</div>
<div id="mri">


<h2 class="statsH2">MRI Integrity Statistics:</h2>
<table class="data generalStats">
	<thead>
      <tr>
            <th>Site</th>
            <th>No Parameter Form Completed</th>
            <th>Nothing in MRI Browser for Form</th>
            <th>No tarchive Entry for Form</th>
            <th>Breakdown of Problems</th>
      </tr>
	</thead>
	<tbody>
      {foreach item=center from=$Centers}
      <tr>
            <td>{$center.LongName}</td>
            <td>{$mri_errors[$center.NumericID].no_parameter}</td>
            <td>{$mri_errors[$center.NumericID].no_browser}</td>
            <td>{$mri_errors[$center.NumericID].no_tarchive}</td>
            <td><a href="?test_name=statistics_mri_site&CenterID={$center.NumericID}">Please Click Here</a></td>
      </tr>
      {/foreach}
	</tbody>
</table>

<h2 class="statsH2"><!--Candidates That Have Completed -->Scan Statistics at All Timepoints:</h2>
<table class="data generalStats">
	<thead>
        <tr>
            <th>Site</th>
            <th></th>
            <th>T1</th>
            <th>FLAIR</th>
            <th>64 DTI</th>
            <th>DTI Fieldmap</th>
            <th>BOLD Fieldmap</th>
    <!--        <th>BOLD Encoding (EN) Complete</th>-->
<!--            <th>BOLD Retrieval (EN) Complete</th>-->
            <th>Resting BOLD</th>
 <!--           <th>BOLD Encoding (Not EN) Complete</th>-->
<!--            <th>BOLD Retrieval (Not EN) Complete</th>-->
            <th>GRE T2*</th>
            <th>ASL</th>
            <th>Total</th>
        </tr>
    </thead>
    <tbody>
       <!--{section name=item loop=$mri_all_scans_done}-->
        <tr>
            <td rowspan ="2">{$mri_all_scans_done[item].Name}</td>
        </tr>
        <tr>
            <td>'Complete' in MRI parameter form</td>
            {foreach from=$mri_all_scans_done item=v key=k}
                {foreach from=$v item=count key=scan}
                    {if $scan neq 'Name'}
                        <td>{$count}</td>
                    {/if}
                {/foreach}
            {/foreach}
<!--            <td>{$mri_all_scans_done[item].T1}</td>
            <td>{$mri_all_scans_done[item].FLAIR}</td>
            <td>{$mri_all_scans_done[item].DTI64}</td>
            <td>{$mri_all_scans_done[item].Fieldmap_DTI}</td>
            <td>{$mri_all_scans_done[item].Fieldmap_BOLD}</td>
            <td>{$mri_all_scans_done[item].BOLD_Resting}</td>
            <td>{$mri_all_scans_done[item].GRE_T2_star}</td>
            <td>{$mri_all_scans_done[item].ASL}</td>
            <td>{$mri_all_scans_done[item].All}</td>-->
         </tr>
         <tr><td></td>
            <td>Scans inserted</td>
            {foreach from=$mri_all_scans_inserted item=v key=k}
                {foreach from=$v item=count key=scan}
                    {if $scan neq 'Name'}
                        <td>{$count}</td>
                    {/if}
                {/foreach}
            {/foreach}
           <!-- <td>{$mri_all_scans_inserted[item].T1}</td>
            <td>{$mri_all_scans_inserted[item].FLAIR}</td>
            <td>{$mri_all_scans_inserted[item].DTI64}</td>
            <td>{$mri_all_scans_inserted[item].Fieldmap_DTI}</td>
            <td>{$mri_all_scans_inserted[item].Fieldmap_BOLD}</td>
            <td>{$mri_all_scans_inserted[item].BOLD_Resting}</td>
            <td>{$mri_all_scans_inserted[item].GRE_T2_star}</td>
            <td>{$mri_all_scans_inserted[item].ASL}</td>
            <td>{$mri_all_scans_inserted[item].All}</td>-->
         </tr>
         <tr><td></td>
            <td>Scans passed QC</td>
            {foreach from=$count_pass item=v key=k}
                {foreach from=$v item=count key=scan}
                    {if $scan neq 'Name'}
                        <td>{$count}</td>
                    {/if}
                {/foreach}
            {/foreach}
<!--            <td>{$count_pass[item].T1}</td>
            <td>{$count_pass[item].FLAIR}</td>
            <td>{$count_pass[item].DTI64}</td>
            <td>{$count_pass[item].Fieldmap_DTI}</td>
            <td>{$count_pass[item].Fieldmap_BOLD}</td>
            <td>{$count_pass[item].BOLD_Resting}</td>
            <td>{$count_pass[item].GRE_T2_star}</td>
            <td>{$count_pass[item].ASL}</td>
            <td>{$count_pass[item].All}</td>-->
         </tr>
 <!--       <tr>
            <td rowspan ="2">{$mri_total_scans_done[item].Name}</td>
        </tr>
        <tr>
            <td>'Complete' in MRI parameter form</td>
            {foreach from=$mri_total_scans_done item=v key=k}
                {foreach from=$v item=count key=scan}
                    {if $scan neq 'Name'}
                        <td>{$count}</td>
                    {/if}
                {/foreach}
            {/foreach}
        </tr>
         <tr>
            <td></td>
            <td>Scans inserted</td>
            {foreach from=$mri_total_scans_inserted item=v key=k}
                {foreach from=$v item=count key=scan}
                    {if $scan neq 'Name'}
                        <td>{$count}</td>
                    {/if}
                {/foreach}
            {/foreach}
        </tr>
         <tr>
            <td></td>
            <td>Scans passed QC</td>
            {foreach from=$total_pass item=v key=k}
                {foreach from=$v item=count key=scan}
                    {if $scan neq 'Name'}
                        <td>{$count}</td>
                    {/if}
                {/foreach}
            {/foreach}
        </tr>-->
        <!--{/section}-->
    </tbody>
</table>

<h2 class="statsH2">Feedback MRI Comments</h2>
<table class="data generalStats">
	<thead>
            <th>Comment</th>
            <th>T1</th>
            <th>FLAIR</th>
            <th>64 DTI</th>
            <th>DTI Fieldmap</th>
            <th>BOLD Fieldmap</th>
    <!--        <th>BOLD Encoding (EN) Complete</th>-->
<!--            <th>BOLD Retrieval (EN) Complete</th>-->
            <th>Resting BOLD</th>
 <!--           <th>BOLD Encoding (Not EN) Complete</th>-->
<!--            <th>BOLD Retrieval (Not EN) Complete</th>-->
            <th>GRE T2*</th>
            <th>ASL</th>
            <th>Total</th>
<!--            {foreach from=$feedback_mri_comments item=comments key=scan}
                <th>{$scan}</th>
            {/foreach}-->
            </thead>
    <tbody>
     {foreach from=$feedback_mri_comments item=count key=comment}
         <tr>
         	<td>{$comment}</td>
     		{foreach from=$count item=number key=scan}
                     <td>{$number}</td>
        	{/foreach}
         </tr>
        {/foreach}
    </tbody>
</table>

{$MRI_Done_Table}


</div>
<div id="scatter">
<form>
<fieldset>
    <legend>Candidate Filters</legend>
    <div>
        Site: {html_options options=$Sites name="site" selected=$CurrentSite.ID id="GraphSite"}
        Administration: 
            <select name="Administration" id="Administration">
                <option value="">Any</option>
                <option value="All">All</option>
                <option value="Partial">Partial</option>
                <option value="None">None</option>
            </select>
        Visit Label: 
            <select name="Visit_label" id="Visit_label">
                <option value="">All</option>
                {foreach from=$Visits item=name key=val}
                <option value="{$name}">{$name}</option>
                {/foreach}
            </select>
    </div>
</fieldset>
<fieldset>
    <legend>Y Axis</legend>
    <div>
        Instrument: 
            <select name="InstrumentY" onChange="changeFieldOptions('y')" id="instrumenty">
            {foreach from=$all_instruments item=name key=val}
                <option value="{$name}">{$name}</option>
            {/foreach}
            </select>
        Field: 
            <select name="FieldY" id="fieldy"></select>
    </div>
</fieldset>
<fieldset>
    <legend>X Axis</legend>
    <div>
        Instrument: 
            <select name="InstrumentX" onChange="changeFieldOptions('x')" id="instrumentx">
            {foreach from=$all_instruments item=name key=val}
                <option value="{$name}">{$name}</option>
            {/foreach}
            </select>
        Field: <select name="FieldX" id="fieldx"></select>
    </div>
</fieldset>
<fieldset>
    <legend>Scatterplot</legend>
    <input type="button" value="Update chart" onClick="graph.RenderChart();" />
    <div id="scatterplot" style="width: 800px; height: 600px; margin: 0 auto"></div>

</fieldset>
</form>
</div>
