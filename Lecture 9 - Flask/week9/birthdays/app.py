import os

from cs50 import SQL
from flask import Flask, flash, jsonify, redirect, render_template, request, session

# Configure application
app = Flask(__name__)

# Ensure templates are auto-reloaded
app.config["TEMPLATES_AUTO_RELOAD"] = True

# Configure CS50 Library to use SQLite database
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
        name = request.form.get("name", "").strip()
        month = request.form.get("month", "")
        day = request.form.get("day", "")

        # TODO: Add the user's entry into the database
         # only insert valid entries
        if name and month.isdecimal() and day.isdecimal():
            if 1 <= int(month) <= 12 and 1 <= int(day) <= 31:
                db.execute("INSERT INTO birthdays (name, month, day) VALUES (?, ?, ?)",
                           name, int(month), int(day))

        return redirect("/")

    else:

        # TODO: Display the entries in the database on index.html
        rows = db.execute("SELECT * FROM birthdays")
        return render_template("index.html", rows = rows)


