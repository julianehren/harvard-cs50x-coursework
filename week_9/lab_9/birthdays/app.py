# Done on June 5-7, 2023

import os

from cs50 import SQL
from flask import Flask, flash, jsonify, redirect, render_template, request, session

# Configure application
app = Flask(__name__)

# Ensure templates are auto-reloaded
app.config["TEMPLATES_AUTO_RELOAD"] = True

# Configure CS50 Library to use SQLite database
# Our file "birthdays.db" is a SQLite database with one table "birthdays", that has four columns: id, name, month, day
db = SQL("sqlite:///birthdays.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/", methods=["GET", "POST"])
def index():
    if request.method == "POST":
        # TODO 4:
        # Before we can add a received form submission to the database, we need to access the form data from index.html
        # You can obtain the data POSTed by the user’s form submission via request.form.get(field) where field represents the name attribute of our form
        name = request.form.get("name")
        month = request.form.get("month")
        day = request.form.get("day")
        # Then, when the / route is requested via POST, add logic to INSERT a new row of data into the birthdays database and then re-render the index page
        db.execute("INSERT INTO birthdays(name, month, day) VALUES(?, ?, ?)", name, month, day)
        return redirect("/")

    else:
        # TODO 1:
        # When the / route is requested via GET (i.e. this "else" condition), add logic to query the birthdays.db database for all birthdays
        # Then pass all of that data to the index.html template, so that all birthdays can be displayed on index.html (see TODO 2 in index.html)
        # You can call db.execute to execute SQL queries within app.py. SELECT will return a list of dictionaries, each representing one row returned by our query
        birthdays = db.execute("SELECT * FROM birthdays")
        return render_template("index.html", birthdays=birthdays)