<form method="post" action="main.php?test_name=document_repository">
<table border="0" class="std">
    <tr>
        <th nowrap="nowrap" colspan="4">Selection Filter</th>
    </tr>
    <tr>
<!--
        <td>{$form.PSCID.label}</td>
        <td>{$form.PSCID.html}</td>-->
        <td>{$form.File_name.label}</td>
        <td>{$form.File_name.html}</td>
        <td>{$form.version.label}</td>
        <td>{$form.version.html}</td>
      <!--  <td>{$form.Instrument.label}</td>
        <td>{$form.Instrument.html}</td>-->
    </tr>
    <tr>
<!--        <td>{$form.visitLabel.label}</td>
        <td>{$form.visitLabel.html}</td>-->
        <td width = "25%">{$form.File_category.label}</td>
        <td width = "25%">{$form.File_category.html}</td>
        <td>{$form.File_type.label}</td>
        <td>{$form.File_type.html}</td>
    </tr>
    <tr>
        <td>{$form.For_site.label}</td>
        <td>{$form.For_site.html}</td>
        <td width = "25%">{$form.uploaded_by.label}</td>
        <td width = "25%">{$form.uploaded_by.html}</td>
    </tr>
    <tr>
        <td nowrap="nowrap" width='10%'></td>
        <td colspan="14" align="right"><input type="submit" name="filter" value="Show Data" class="button" />&nbsp;<input type="button" name="reset" value="Clear Form" class="button" onclick="location.href='main.php?test_name=document_repository&reset=true'" /></td>
    </tr>
</table>
</form>

<br>
<!-- <h2><font color="red">Note: Phase 2 reliability forms are unavailable at the moment as the system is being upgraded.</font></h2> -->

<!--  title table with pagination -->
<table border="0" valign="bottom" width="100%">
<tr>
    <td class="controlPanelSection">
      {if $Normal_Perm}
        <a href="main.php?test_name=document_repository&showEARLI="><!--IBIS Videos--></a> 
      {/if}
    </td>
</tr>
<tr>
    <!-- title -->
  
    <td class="controlPanelSection">
      <a href="main.php?test_name=file_upload">
        Upload a New File
      </a>

    </td>
</tr>
</table>

<!--  title table with pagination -->
<table border="0" valign="bottom" width="100%">
<tr>
    <!-- title -->
    <td class="controlPanelSection">List of Log Entries</td>

    <!-- display pagination links -->
    <td align="right">{$page_links}</td>
</tr>
</table>

<!-- start data table -->
<table border="0" width="100%" class="listColorCoded">
<tr>
 <th nowrap="nowrap">No.</th>
    <!-- print out column headings - quick & dirty hack -->
    {section name=header loop=$headers}
        <th nowrap="nowrap">
          <a href="main.php?test_name=document_repository&filter[order][field]={$headers[header].name}&filter[order][fieldOrder]={$headers[header].fieldOrder}">
            {$headers[header].displayName}
          </a>
        </th>
    {/section}
</tr>

{section name=item loop=$items}
    <tr>
    <!-- print out data rows -->
    {section name=piece loop=$items[item]}
    

	{if $items[item][piece].name == "File_name"}
	   <td nowrap="nowrap">
        <a href="{$items[item][piece].Data_dir}{$items[item][piece].value}" target="_blank">{$items[item][piece].value}</a> {if !empty($items[item][piece].File_size)}({$items[item][piece].File_size}){/if}
      </td>
   {elseif $items[item][piece].name == "record_id"}
      <td nowrap="nowrap">
          <a href="main.php?test_name=file_edit&identifier={$items[item][piece].value}" target="_blank">Edit</a> 
        </td>
	 {else}
	     <td nowrap="nowrap">{$items[item][piece].value}</td>
    {/if}
   </td>
    {/section}
    </tr>           
{sectionelse}
    <tr><td colspan="15">No files found.</td></tr>
{/section}
                    
<!-- end data table -->
</table>
