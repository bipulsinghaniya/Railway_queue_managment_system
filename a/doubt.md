<!-- #define CYAN "\033[36m"
is a C/C++ preprocessor macro definition used to print colored text in the console.
 -->


<!-- 
Good question 👍

#define RESET "\033[0m" is not a color — it’s a reset code.

🔹 Meaning: "\033[0m" tells the terminal:
 “Stop using any color or style and go back to the default text format.” -->




<!-- 
 getline(cin, name);

This reads a full line of text from the user input and stores it in the variable name.

⚡ Unlike cin >> name, which stops reading at the first space,
getline() reads the entire input — even names with spaces like Bipul Singhaniya. -->





<!-- 




🧩 regex_match(name, regex("^[A-Za-z ]+$"))

This line uses a regular expression (regex) to validate that the name contains only alphabets and spaces.

Let’s break the pattern "^[A-Za-z ]+$":

Symbol	Meaning
^	Start of the string
[A-Za-z ]	Allows uppercase A–Z, lowercase a–z, and space
+	Means “one or more” of the allowed characters
$	End of the string

✅ So this pattern matches names like:

"Bipul"

"Bipul Singhaniya"

"John Doe"

❌ But it rejects:

"Bipul123" (digits not allowed)

"Bipul@Singh" (special characters not allowed)

"" (empty name handled earlier)

🧩 if (regex_match(...)) break;

If the name matches the allowed pattern →
the loop breaks, meaning we got a valid name ✅ -->




<!-- 
age = getIntInput();
Here, instead of using cin >> age;, the program uses a custom function called getIntInput().

✅ Why?
Because cin >> age can cause problems if the user types letters instead of numbers.
For example, if someone enters "abc", the program may behave unpredictably.

So getIntInput() is used to make the program safe — it repeatedly asks the user until a valid integer is entered. -->