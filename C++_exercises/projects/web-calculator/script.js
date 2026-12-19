const display = document.getElementById('display');

// Track whether the previous action was a calculation
let calculationFinished = false;


// APPEND VALUES
function appendToDisplay(value) {

    if (display.value === 'Error') {
        display.value = '';
    }

    // Start a new calculation when a number is entered after equals
    if (calculationFinished && /[\d.]/.test(value)) {
        display.value = '';
    }

    calculationFinished = false;

    display.value += value;
}


// CLEAR DISPLAY
function clearDisplay() {
    display.value = '';
    calculationFinished = false;
}


// DELETE LAST CHARACTER
function deleteLast() {

    if (display.value === 'Error') {
        display.value = '';
    } else {
        display.value = display.value.slice(0, -1);
    }

    calculationFinished = false;
}


// CALCULATE RESULT
function calculateResult() {

    const expression = display.value;

    if (expression.trim() === '') return;

    // Allow only numbers, decimal points and basic operators
    if (!/^[\d+\-*/.() ]+$/.test(expression)) {
        display.value = 'Error';
        return;
    }

    try {

        // Evaluate the expression
        const result = Function('"use strict"; return (' + expression + ')')();

        // Check for invalid results
        if (!Number.isFinite(result)) {
            display.value = 'Error';
            return;
        }

        // Round floating-point results
        const roundedResult = Number(result.toFixed(10));

        display.value = roundedResult;

        calculationFinished = true;

    } catch (error) {

        display.value = 'Error';

    }
}


// HANDLE FORM SUBMISSION
document.querySelector('form').addEventListener('submit', function(event) {

    event.preventDefault();

    calculateResult();

});

