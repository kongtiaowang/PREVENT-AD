<br />
<form method="post" name="participant_status" id="participant_status">

<div class="panel panel-primary">
    <div class="panel-heading">
        Participant Status
    </div>
    <div class="panel-body">
        <div class="row">
                <label class="col-sm-2">{$form.pscid.label}</label>
                <div class="col-sm-8">
                    {$pscid}
                </div>
        </div>
        <div class="row">
                <label class="col-sm-2">{$form.entry_staff.label}</label>
                <div class="col-sm-8">
                    {$form.entry_staff.html}
                </div>
        </div>
        <div class="row">
                <label class="col-sm-2">{$form.data_entry_date.label}</label>
                <div class="col-sm-8">
                    {$form.data_entry_date.html}
                </div>
        </div>

        <div class="row">
                <label class="col-sm-2">{$form.participant_status.label}</label>
                <div class="col-sm-8">
                    {$form.participant_status.html}
                        {if $form.errors.participant_status}
                            <span class='error'>{$form.errors.participant_status}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.reason_specify_group.label}</label>
                <div class="col-sm-8">
                    {$form.reason_specify_group.html}
                        {if $form.errors.reason_specify_group}
                            <span class='error'>{$form.errors.reason_specify_group}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.withdrawal_reasons.label}</label>
                <div class="col-sm-8">
                    {$form.withdrawal_reasons.html}
                        {if $form.errors.withdrawal_reasons}
                            <span class='error'>{$form.errors.withdrawal_reasons}</span>
                        {/if}
                </div>
        </div>
        <div class="row">
                <label class="col-sm-2">{$form.withdrawal_reasons_other_specify_group.label}</label>
                <div class="col-sm-8">
                    {$form.withdrawal_reasons_other_specify_group.html}
                        {if $form.errors.withdrawal_reasons_other_specify_group}
                            <span class='error'>{$form.errors.withdrawal_reasons_other_specify_group}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.dna_collected_eligibility.label}</label>
                <div class="col-sm-8">
                    {$form.dna_collected_eligibility.html}
                        {if $form.errors.dna_collected_eligibility}
                            <span class='error'>{$form.errors.dna_collected_eligibility}</span>
                        {/if}
                </div>
        </div>
        <div class="row">
                <label class="col-sm-2">{$form.dna_request_destroy.label}</label>
                <div class="col-sm-8">
                    {$form.dna_request_destroy.html}
                        {if $form.errors.dna_request_destroy}
                            <span class='error'>{$form.errors.dna_request_destroy}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.dna_destroy_date_group.label}</label>
                <div class="col-sm-8">
                    {$form.dna_destroy_date_group.html}
                        {if $form.errors.dna_destroy_date_group}
                            <span class='error'>{$form.errors.dna_destroy_date_group}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.MCI_converter.label}</label>
                <div class="col-sm-8">
                    {$form.MCI_converter.html}
                        {if $form.errors.MCI_converter}
                            <span class='error'>{$form.errors.MCI_converter}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.MCI_converter_confirmed_onset.label}</label>
                <div class="col-sm-8">
                    {$form.MCI_converter_confirmed_onset.html}
                        {if $form.errors.MCI_converter_confirmed_onset}
                            <span class='error'>{$form.errors.MCI_converter_confirmed_onset}</span>
                        {/if}
                </div>
        </div>
    </div>
    <div class="panel-heading">
        Naproxen Participant Status
    </div>
    <div class="panel-body">
        <div class="row">
                <label class="col-sm-2">{$form.naproxen_eligibility.label}</label>
                <div class="col-sm-8">
                    {$form.naproxen_eligibility.html}
                        {if $form.errors.naproxen_eligibility}
                            <span class='error'>{$form.errors.naproxen_eligibility}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.naproxen_eligibility_reason_specify_group.label}</label>
                <div class="col-sm-8">
                    {$form.naproxen_eligibility_reason_specify_group.html}
                        {if $form.errors.naproxen_eligibility_reason_specify_group}
                            <span class='error'>{$form.errors.naproxen_eligibility_reason_specify_group}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.naproxen_eligibility_status.label}</label>
                <div class="col-sm-8">
                    {$form.naproxen_eligibility_status.html}
                        {if $form.errors.naproxen_eligibility_status}
                            <span class='error'>{$form.errors.naproxen_eligibility_status}</span>
                        {/if}
                </div>
        </div>
        <div class="row">
                <label class="col-sm-2">{$form.naproxen_excluded_reason_specify_group.label}</label>
                <div class="col-sm-8">
                    {$form.naproxen_excluded_reason_specify_group.html}
                        {if $form.errors.naproxen_excluded_reason_specify_group}
                            <span class='error'>{$form.errors.naproxen_excluded_reason_specify_group}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.naproxen_withdrawal_reasons.label}</label>
                <div class="col-sm-8">
                    {$form.naproxen_withdrawal_reasons.html}
                        {if $form.errors.naproxen_withdrawal_reasons}
                            <span class='error'>{$form.errors.naproxen_withdrawal_reasons}</span>
                        {/if}
                </div>
        </div>
        <div class="row">
                <label class="col-sm-2">{$form.naproxen_withdrawal_reasons_other_specify_group.label}</label>
                <div class="col-sm-8">
                    {$form.naproxen_withdrawal_reasons_other_specify_group.html}
                        {if $form.errors.naproxen_withdrawal_reasons_other_specify_group}
                            <span class='error'>{$form.errors.naproxen_withdrawal_reasons_other_specify_group}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.naproxen_ITT.label}</label>
                <div class="col-sm-8">
                    {$form.naproxen_ITT.html}
                        {if $form.errors.naproxen_ITT}
                            <span class='error'>{$form.errors.naproxen_ITT}</span>
                        {/if}
                </div>
        </div>
        <div class="row">
                <label class="col-sm-2">{$form.naproxen_mITT.label}</label>
                <div class="col-sm-8">
                    {$form.naproxen_mITT.html}
                        {if $form.errors.naproxen_mITT}
                            <span class='error'>{$form.errors.naproxen_mITT}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.naproxen_treatment_assignment.label}</label>
                <div class="col-sm-8">
                    {$form.naproxen_treatment_assignment.html}
                </div>
        </div>
    </div>
    <div class="panel-heading">
        Probucol Participant Status
    </div>
    <div class="panel-body">
        <div class="row">
                <label class="col-sm-2">{$form.probucol_eligibility.label}</label>
                <div class="col-sm-8">
                    {$form.probucol_eligibility.html}
                        {if $form.errors.probucol_eligibility}
                            <span class='error'>{$form.errors.probucol_eligibility}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.probucol_eligibility_reason_specify_group.label}</label>
                <div class="col-sm-8">
                    {$form.probucol_eligibility_reason_specify_group.html}
                        {if $form.errors.probucol_eligibility_reason_specify_group}
                            <span class='error'>{$form.errors.probucol_eligibility_reason_specify_group}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.probucol_eligibility_status.label}</label>
                <div class="col-sm-8">
                    {$form.probucol_eligibility_status.html}
                        {if $form.errors.probucol_eligibility_status}
                            <span class='error'>{$form.errors.probucol_eligibility_status}</span>
                        {/if}
                </div>
        </div>
        <div class="row">
                <label class="col-sm-2">{$form.probucol_excluded_reason_specify_group.label}</label>
                <div class="col-sm-8">
                    {$form.probucol_excluded_reason_specify_group.html}
                        {if $form.errors.probucol_excluded_reason_specify_group}
                            <span class='error'>{$form.errors.probucol_excluded_reason_specify_group}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.probucol_withdrawal_reasons.label}</label>
                <div class="col-sm-8">
                    {$form.probucol_withdrawal_reasons.html}
                        {if $form.errors.probucol_withdrawal_reasons}
                            <span class='error'>{$form.errors.probucol_withdrawal_reasons}</span>
                        {/if}
                </div>
        </div>
        <div class="row">
                <label class="col-sm-2">{$form.probucol_withdrawal_reasons_other_specify_group.label}</label>
                <div class="col-sm-8">
                    {$form.probucol_withdrawal_reasons_other_specify_group.html}
                        {if $form.errors.probucol_withdrawal_reasons_other_specify_group}
                            <span class='error'>{$form.errors.probucol_withdrawal_reasons_other_specify_group}</span>
                        {/if}
                </div>
        </div>
    </div>
    <div class="panel-heading">
        MCI Participant Status
    </div>
    <div class="panel-body">
        <div class="row">
                <label class="col-sm-2">{$form.mci_eligibility.label}</label>
                <div class="col-sm-8">
                    {$form.mci_eligibility.html}
                        {if $form.errors.mci_eligibility}
                            <span class='error'>{$form.errors.mci_eligibility}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.mci_eligibility_reason_specify_group.label}</label>
                <div class="col-sm-8">
                    {$form.mci_eligibility_reason_specify_group.html}
                        {if $form.errors.mci_eligibility_reason_specify_group}
                            <span class='error'>{$form.errors.mci_eligibility_reason_specify_group}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.mci_eligibility_status.label}</label>
                <div class="col-sm-8">
                    {$form.mci_eligibility_status.html}
                        {if $form.errors.mci_eligibility_status}
                            <span class='error'>{$form.errors.mci_eligibility_status}</span>
                        {/if}
                </div>
        </div>
        <div class="row">
                <label class="col-sm-2">{$form.mci_excluded_reason_specify_group.label}</label>
                <div class="col-sm-8">
                    {$form.mci_excluded_reason_specify_group.html}
                        {if $form.errors.mci_excluded_reason_specify_group}
                            <span class='error'>{$form.errors.mci_excluded_reason_specify_group}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.mci_withdrawal_reasons.label}</label>
                <div class="col-sm-8">
                    {$form.mci_withdrawal_reasons.html}
                        {if $form.errors.mci_withdrawal_reasons}
                            <span class='error'>{$form.errors.mci_withdrawal_reasons}</span>
                        {/if}
                </div>
        </div>
        <div class="row">
                <label class="col-sm-2">{$form.mci_withdrawal_reasons_other_specify_group.label}</label>
                <div class="col-sm-8">
                    {$form.mci_withdrawal_reasons_other_specify_group.html}
                        {if $form.errors.mci_withdrawal_reasons_other_specify_group}
                            <span class='error'>{$form.errors.mci_withdrawal_reasons_other_specify_group}</span>
                        {/if}
                </div>
        </div>
    </div>
    <div class="panel-heading">
        Participant Status Data Changed
    </div>
    <div class="panel-body">
        <div class="row">
                <label class="col-sm-2">{$form.data_changed_date.label}</label>
                <div class="col-sm-8">
                    {$form.data_changed_date.html}
                        {if $form.errors.data_changed_date}
                            <span class='error'>{$form.errors.data_changed_date}</span>
                        {/if}
                </div>
        </div>
        <br>
        <div class="row">
                <label class="col-sm-2">{$form.only_DNA.label}</label>
                <div class="col-sm-8">
                    {$form.only_DNA.html}
                        {if $form.errors.only_DNA}
                            <span class='error'>{$form.errors.only_DNA}</span>
                        {/if}
                </div>
        </div>
    </div>
    <br>
        {if not $success}
            <input class="btn btn-sm btn-primary col-sm-offset-2" name="fire_away" value="Save" type="submit" />
        {/if}
            <input class="btn btn-sm btn-primary" onclick="location.href='{$baseurl}/timepoint_list/?candID={$candID}'" value="Return to profile" type="button" />

    <br>
    <br>
    <div class="panel-heading">
        Participant Status History
    </div>
        <div class="table-responsive">
        <table class="table table-hover table-bordered dynamictable">
            <thead>
                <tr class="info">
                    <th><b>Global</b></th>
                    <th><b>MCI Converter</b></th>
                    <th><b>MCI Converter Onset</b></th>
                    <th><b>NAP Eligibility</b></th>
                    <th><b>NAP Excluded Reason</b></th>
                    <th><b>NAP Status</b></th>
                    <th><b>NAP ITT</b></th>
                    <th><b>NAP mITT</b></th>
                    <th><b>PRO Eligibility</b></th>
                    <th><b>PRO Excluded Reason</b></th>
                    <th><b>PRO Status</b></th>
                    <th><b>MCI Eligibility</b></th>
                    <th><b>MCI Excluded Reason</b></th>
                    <th><b>MCI Status</b></th>
                    <th><b>Data Entry Staff</b></th>
                    <th><b>Status Changed Date</b></th>
                    <th><b>Last Data Entry Date</b></th>
                </tr>
            </thead>
            <tbody>
                {foreach from=$history_list item=row}
                    <tr>
                        {foreach from=$row item=value key=name}
                            {if $value == 'active'}
                                <td>Active</td>
                            {elseif $value == 'stop_medication_active'}
                                <td>Stop Medication Active</td>
                            {elseif $value == 'withdrawn'}
                                <td>Withdrawn</td>
                            {elseif $value == 'excluded'}
                                <td>Excluded</td>
                            {elseif $value == 'death'}
                                <td>Death</td>
                            {elseif $value == 'completed'}
                                <td>Completed</td>
                            {elseif $value == 'stop_medication_completed'}
                                <td>Stop Medication Completed</td>
                            {else}
                                <td>{$value}</td>
                            {/if}
                        {/foreach}
                    </tr>
                {/foreach}
            </tbody>
        </table>
        </div>

</div>
{$form.hidden}
</form>
