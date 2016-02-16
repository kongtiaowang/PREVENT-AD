<form method="post" name="new_final_review" id="final_review">
{if $conflicts}
<ul class="error">
{foreach from=$conflicts item=conflict}
    <li>{$conflict}</li>
    {/foreach}
</ul>
{/if}

<h1>General Information</h1>

    <div class="col-sm-8 col-md-6 col-xs-12">
        <div class="col-xs-12">
            <label class="col-xs-6">{$form.PSCID.label}</label>
            <div class="col-xs-6">{$form.PSCID.html}</div>
        </div>
        <div class="col-xs-12">
            <label class="col-xs-6">{$form.CandID.label}</label>
            <div class="col-xs-6">{$form.CandID.html}</div>
        </div>
        <div class="col-xs-12">
            <label class="col-xs-6">{$form.Gender.label}</label>
            <div class="col-xs-6">{$form.Gender.html}</div>
        </div>
        <div class="col-xs-12">
            <label class="col-xs-6">{$form.Age.label}</label>
            <div class="col-xs-6">{$form.Age.html}</div>
        </div>
        <div class="col-xs-12">
            <label class="col-xs-6">{$form.Visit_label.label}</label>
            <div class="col-xs-6">{$form.Visit_label.html}</div>
        </div>
        <div class="col-xs-12">
            <label class="col-xs-6">{$form.DICOM_Folder_Name.label}</label>
            <div class="col-xs-6">{$form.DICOM_Folder_Name.html}</div>
        </div>
        <div class="col-xs-12">
            <label class="col-xs-6">Go to:</label>
            <div class="col-xs-6">
                <a href="main.php?test_name=imaging_browser&subtest=viewSession&sessionID={$form.SessionID.html}" target="_blank">Imaging Browser</a>
            </div>
            <div class="col-xs-6 col-xs-offset-6">
                <a href="main.php?test_name=mri_parameter_form&candID={$form.CandID.html}&sessionID={$form.SessionID.html}&commentID={$mri_comment_id}" target="_blank">MRI Parameter Form</a></br>
            </div>
            <div class="col-xs-6 col-xs-offset-6">
                <a href="main.php?test_name=general_medical_history&candID={$form.CandID.html}&sessionID={$form.SessionID.html}&commentID={$gen_med_comment_id}" target="_blank">General Medical History</a></td>
            </div>
        </div>
    </div>

<div class="row">
    <div class="col-xs-12">
        <h1>Review Values</h1>
    </div>
</div>

<table width="80%" class="std">
<tr>
    <th>Field</th>
    <th colspan="2">Project Reviews</th>
<!--    <th>Site Review</th>-->
</tr>
<tr>
    <th>&nbsp;</th>
    <th>Final Review</th>
    <th>Extra Review</th>
<!--    <th>&nbsp;</th>-->
</tr>
<tr>
    <td>{$form.Final_Examiner.label}</td>
    <td>{$form.Final_Examiner.html}</td>
    <td>{$form.Final_Examiner2.html}</td>
<!--    <td>{$form.Original_Examiner.html}</td>-->
</tr>
<tr>
    <td>{$form.Review_Done.label}</td>
    <td>{$form.Review_Done.html}</td>
    <td>{$form.Review_Done2.html}</td>
<!--    <td>{$form.Original_Scan_Done.html}</td>-->
</tr>
<tr>
    <td>{$form.Final_Review_Results.label}</td>
    <td>{$form.Final_Review_Results.html}</td>
    <td>{$form.Final_Review_Results2.html}</td>
<!--    <td>{$form.Original_Review_Results.html}</td>-->
</tr>
<tr>
    <td>{$form.Final_Exclusionary.label}</td>
    <td>{$form.Final_Exclusionary.html}</td>
    <td>{$form.Final_Exclusionary2.html}</td>
<!--    <td>{$form.Original_Exclusionary.html}</td>-->
</tr>
<!--
<tr>
    <td>{$form.SAS.label}</td>
    <td>{$form.SAS.html}</td>
    <td>{$form.SAS2.html}</td>
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.PVS.label}</td>
    <td>{$form.PVS.html}</td>
    <td>{$form.PVS2.html}</td>
    <td>&nbsp;</td>
</tr>
-->
<tr>
    <td>{$form.Final_Incidental_Findings.label}</td>
    <td>{$form.Final_Incidental_Findings.html}</td>
    <td>{$form.Final_Incidental_Findings2.html}</td>
<!--    <td>{$form.Original_Incidental_Findings.html}</td>-->
</tr>
<tr>
    <td>{$form.Finalized.label}</td>
    <td>{$form.Finalized.html}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
</tr>
</table>

<table width="80%" class="std">
<th colspan='6'>Incidental Findings</th>
<tr>
    <td>{$form.T1_review.label}</td>
    <td>&nbsp;</td>
    <td>{$form.T1_review.html}</td>
    <td>{$form.T1_findings.label}</td>
    <td>{$form.T1_findings.html}</td>
</tr>
<tr>
    <td>{$form.FLAIR_review.label}</td>
    <td>&nbsp;</td>
    <td>{$form.FLAIR_review.html}</td>
    <td>{$form.FLAIR_findings.label}</td>
    <td>{$form.FLAIR_findings.html}</td>
</tr>
<tr>
    <td>{$form.GRE_T2_star_review.label}</td>
    <td>&nbsp;</td>
    <td>{$form.GRE_T2_star_review.html}</td>
    <td>{$form.GRE_T2_star_findings.label}</td>
    <td>{$form.GRE_T2_star_findings.html}</td>
</tr>
<tr>
    <td>{$form.DTI64_review.label}</td>
    <td>&nbsp;</td>
    <td>{$form.DTI64_review.html}</td>
    <td>{$form.DTI64_findings.label}</td>
    <td>{$form.DTI64_findings.html}</td>
</tr>
<tr>
    <td>{$form.general_comments.label}</td>
    <td>&nbsp;</td>
    <td>{$form.general_comments.html}</td>
</tr>
<th colspan='6'>Rotterdam Scan Study (RSS) Scale for White Matter Lesions (WML) Rating</th>
<tr>
    <td>{$form.flair_desc.label}</td>
</tr>
<tr>
    <td>{$form.fazekas_score.label}</td>
    <td>&nbsp;</td>
    <td>{$form.fazekas_score.html}</td>
</tr>
<tr>
    <td>{$form.any_WML.label}</td>
    <td>&nbsp;</td>
    <td>{$form.any_WML.html}</td>
</tr>
<tr>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    <th>Right</th>
    <th>Left</th>
</tr>
<tr>
    <td>{$form.frontal_subcortical.label}</td>
</tr>
<tr>
<!--{foreach from=$frontal_subcortical item=row}
{foreach from=$row item=r}
{foreach from=$r item=p}
{foreach from=$p item=q}
<td>{$q}</td>
        {/foreach}
        {/foreach}
        {/foreach}
        {/foreach}-->
        </tr>
<tr>
    <td>{$form.frontal_subcortical_h1.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions1}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.frontal_subcortical_h2.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions2}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.frontal_subcortical_h3.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions3}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.parietal_subcortical.label}</td>
</tr>
<tr>
    <td>{$form.parietal_subcortical_h4.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions4}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.parietal_subcortical_h5.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions5}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.parietal_subcortical_h6.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions6}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.occipital_subcortical.label}</td>
</tr>
<tr>
    <td>{$form.occipital_subcortical_h7.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions7}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.occipital_subcortical_h8.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions8}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.occipital_subcortical_h9.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions9}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.temporal_subcortical.label}</td>
</tr>
<tr>
    <td>{$form.temporal_subcortical_h10.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions10}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.temporal_subcortical_h11.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions11}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.temporal_subcortical_h12.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions12}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>

<tr>
    <td>{$form.whole_brain_subcortical.label}</td>
</tr>
<tr>
    <td>{$form.whole_brain_subcortical_h13.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions13}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.whole_brain_subcortical_h14.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions14}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.whole_brain_subcortical_h15.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions15}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr> 
<tr>
    <td>{$form.total_subcortical_h1.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$total_subcortical1}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr> 
<tr>
    <td>{$form.total_subcortical_h2.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$total_subcortical2}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr> 
<tr>
    <td>{$form.total_subcortical_h3.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$total_subcortical3}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr> 
<tr>
    <td>{$form.total_subcortical_h7.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$total_subcortical7}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr> 
<tr>
    <td>{$form.total_subcortical_h4.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$total_subcortical4}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr> 
<tr>
    <td>{$form.total_subcortical_h5.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$total_subcortical5}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr> 
<tr>
    <td>{$form.total_subcortical_h6.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$total_subcortical6}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.total_subcortical_h8.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$total_subcortical8}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td colspan="5"><hr/></td>
</tr>
<tr>
    <td>{$form.periventricular.label}</td>
</tr>
<tr>
    <td>{$form.periventricular_h16.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions16}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.periventricular_h17.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions17}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.periventricular_h18.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions18}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr> 
<tr>
    <td>{$form.periventricular_h19.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$questions19}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.total_periventricular_h1.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$total_periventricular1}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.total_periventricular_h2.label}</td>
    <td>&nbsp;</td>
    <td>&nbsp;</td>
    {foreach key=label item=value from=$total_periventricular2}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>


<th colspan='5'>Brain Observer Micro Bleed Scale (BOMBS)</th>
<tr>
    <td>{$form.t2_desc.label}</td>
</tr>
<tr>
    <td>{$form.any_BMBs.label}</td>
    <td>{$form.any_BMBs.html}</td>
</tr>
<tr>
    <td>{$form.1_2_BMBs.label}</td>
    <td>{$form.1_2_BMBs.html}</td>
</tr>
<tr>
    <td>{$form.uncertain_BMBs.label}</td>
    <td>{$form.uncertain_BMBs.html}</td>
</tr>
<tr>
    <td>&nbsp;</td>
    <th colspan='2'>Right</th>
    <th colspan='2'>Left</th>
</tr>
<tr>
    <td>&nbsp;</td>
    <th>Certain</td>
    <th>Uncertain</td>
    <th>Certain</td>
    <th>Uncertain</td>
    </tr>
<tr>
<td>{$form.cortex.label}</td>
</tr>
<tr>
    <td>{$form.cortex_h1.label}</td>
    {foreach key=label item=value from=$qs1}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.cortex_h2.label}</td>
    {foreach key=label item=value from=$qs2}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
<td>{$form.subcortical.label}</td>
</tr>
<tr>
    <td>{$form.subcortical_h3.label}</td>
    {foreach key=label item=value from=$qs3}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.subcortical_h4.label}</td>
    {foreach key=label item=value from=$qs4}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
<td>{$form.basal.label}</td>
</tr>
<tr>
    <td>{$form.basal_h5.label}</td>
    {foreach key=label item=value from=$qs5}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.basal_h6.label}</td>
    {foreach key=label item=value from=$qs6}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
<td>{$form.internal_external.label}</td>
</tr>
<tr>
    <td>{$form.internal_external_h7.label}</td>
    {foreach key=label item=value from=$qs7}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.internal_external_h8.label}</td>
    {foreach key=label item=value from=$qs8}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
<td>{$form.thalamus.label}</td>
</tr>
<tr>
    <td>{$form.thalamus_h9.label}</td>
    {foreach key=label item=value from=$qs9}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.thalamus_h10.label}</td>
    {foreach key=label item=value from=$qs10}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
<td>{$form.brainstem.label}</td>
</tr>
<tr>
    <td>{$form.brainstem_h11.label}</td>
    {foreach key=label item=value from=$qs11}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.brainstem_h12.label}</td>
    {foreach key=label item=value from=$qs12}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
<td>{$form.cerebellum.label}</td>
</tr>
<tr>
    <td>{$form.cerebellum_h13.label}</td>
    {foreach key=label item=value from=$qs13}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.cerebellum_h14.label}</td>
    {foreach key=label item=value from=$qs14}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.total_microbleeds_h1.label}</td>
    {foreach key=label item=value from=$total_microbleeds1}
    <td>{$form.$label.html}</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.total_microbleeds_h2.label}</td>
    {foreach key=label item=value from=$total_microbleeds2}
    <td>{$form.$label.html}</td>
    <td>&nbsp;</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
    <td>{$form.total_microbleeds_h3.label}</td>
    {foreach key=label item=value from=$total_microbleeds3}
    <td>{$form.$label.html}</td>
    <td>&nbsp;</td>
    {/foreach}
    <td>&nbsp;</td>
</tr>
<tr>
<td>&nbsp;</nbsp>
</tr>
<tr>
    <td>{$form.findings_exclusionary.label}</td>
    <td>{$form.findings_exclusionary.html}</td>
</tr>
<tr>
<td>&nbsp;</nbsp>
</tr>
</table>
<input type="submit" name="fire_away" value="Save" />
	
{$form.hidden}
</form>
<h1>Change Log</h1>
<table class="std">
<tr>
<th>Time</th>
<th>User</th>
<th>Field</th>
<th>Old Value</th>
<th>New Value</th>
</tr>
{$form.history.html}
</table>
