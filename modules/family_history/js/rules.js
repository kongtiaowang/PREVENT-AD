function firstdegreevalidate() {

    var valid = true;

    if ($("#family_member").val() === "") {
        alert("Family Member needs a value");
        valid = false;
    } else if ($("#living_age").val() === "") {
        alert(" needs a value");
        valid = false;
    } else if ($("#death_age").val() === "") {
        alert(" needs a value");
        valid = false;
    } else if ($("#death_age").val() !== "" && $("#death_age").val().length <= 3 ) {
        if ($("#death_cause").val() === "" && $("#death_cause_status").val() === "") {
            alert("double needs a value");
            valid = false;
        }
    }

    if ($("#ad_dementia").val() === "") {
        alert("ad_dementia needs a value");
        valid = false;
    } else if ($("#ad_dementia").val() !== "" && $("#ad_dementia_age").val() === "") {
        alert("ad_dementia_age needs a value");
        valid = false;
    } else if ($("#ad_dementia").val() !== "" && $("#diagnosis_history").val() === "" && $("#diagnosis_history_status").val() === "") {
        alert("diagnosis_history needs a value");
        valid = false;
    }

    return valid;

}

function adothervalidate() {

return true;
}

function memoryproblemothersvalidate() {

return true;
}
