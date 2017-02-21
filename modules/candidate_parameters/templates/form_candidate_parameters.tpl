<br />
<form method="post" name="candidate_parameters" id="candidate_parameters">

    <h3>Candidate Info</h3>

    {foreach from=$form.errors item=error}
    <div class="col-sm-12">
        <label class="error col-sm-12">{$error}</label>
    </div>
    {/foreach}
	
    {foreach from=$elements_list item=element}
        <div class="form-group col-sm-12">
                <label class="col-sm-2">{$form.$element.label}</label>
                <div class="col-sm-2">{$form.$element.html}</div>
        </div>
	{/foreach}

    {if not $success}
        <div class="form-group col-sm-12">
                <div class="col-sm-2 col-sm-offset-2"><input class="btn btn-primary col-sm-12" name="fire_away" value="Save" type="submit" /></div>
        </div>
    {/if}
        <div class="form-group col-sm-12">
                <div class="col-sm-2 col-sm-offset-2"><input class="btn btn-primary col-sm-12" onclick="location.href='main.php?test_name=timepoint_list&candID={$candID}'" value="Return to profile" type="button" /></div>
        </div>
{$form.hidden}
</form>
