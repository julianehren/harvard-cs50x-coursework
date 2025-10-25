# Done on June 6, 2023

from flask import Flask, render_template, request

app = Flask(__name__)

COLORS = ["red", "blue"]


@app.route("/", methods=["GET", "POST"])
def index():
    if request.method == "GET":
        return render_template("index.html")
    else:
        # We’ll likely want to add some additional input validation, however, instead of simply trusting our users to send only the values “blue” or “red” via POST
        # What additional code could you add to ensure the colors we receive are valid colors? Probably something like this:
        # if request.form.get("color") not in COLORS:
        # return render_template("failure.html")

        print("Form submitted!")                            # Prints to the terminal, for debugging’s sake
        color = request.form.get("color")                   # Store the value of the “color” input in a variable also called "color"
        return render_template("color.html", color=color)   # Pass the value of the "color" variable into the new "color.html" file under the very same name "color"