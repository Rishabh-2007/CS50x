import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    """Show portfolio of stocks"""
    stocks = db.execute("""SELECT symbol, SUM(shares) AS total_shares FROM transactions
                           WHERE user_id = ? GROUP BY symbol HAVING SUM(shares) > 0""",
                        session["user_id"])

    cash = db.execute("SELECT cash FROM users WHERE id = ?",
                      session["user_id"])[0]["cash"]
    total_value = cash

    # add current name, price and value to each holding
    for stock in stocks:
        quote = lookup(stock["symbol"])
        if quote is None:
            return apology("Could not get stock price", 400)
        stock["name"] = quote["name"]
        stock["price"] = quote["price"]
        stock["value"] = quote["price"] * stock["total_shares"]
        total_value += stock["value"]

    return render_template("index.html", stocks=stocks, cash=cash, total_value=total_value)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol", "").strip()
        shares = request.form.get("shares", "")

        # validate input
        if not symbol:
            return apology("Symbol is required", 400)
        if not shares.isdecimal() or int(shares) <= 0:
            return apology("Shares must be a positive integer", 400)

        stock = lookup(symbol)
        if stock is None:
            return apology("Invalid symbol", 400)

        shares = int(shares)
        cost = stock["price"] * shares

        # check that the user can afford it
        cash = db.execute("SELECT cash FROM users WHERE id = ?",
                          session["user_id"])[0]["cash"]
        if cost > cash:
            return apology("Not enough cash", 400)

        # record the purchase and deduct the cash
        db.execute("INSERT INTO transactions (user_id, symbol, shares, price) VALUES (?, ?, ?, ?)",
                   session["user_id"], stock["symbol"], shares, stock["price"])
        db.execute("UPDATE users SET cash = cash - ? WHERE id = ?",
                   cost, session["user_id"])

        flash("Bought!")
        return redirect("/")

    return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    transactions = db.execute("""SELECT symbol, shares, price, timestamp FROM transactions
                                 WHERE user_id = ? ORDER BY timestamp DESC, id DESC""",
                              session["user_id"])

    for transaction in transactions:
        transaction["type"] = "Buy" if transaction["shares"] > 0 else "Sell"
        transaction["shares"] = abs(transaction["shares"])

    return render_template("history.html", transactions=transactions)


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get(
                "username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    if request.method == "POST":
        symbol = request.form.get("symbol")
        quote = lookup(symbol)
        if not quote:
            return apology("Invalid symbol", 400)
        else:
            return render_template("quote.html", quote=quote)
    else:
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    # Clear previous session
    session.clear()

    if request.method == "POST":
        # credentials
        if not request.form.get("username"):
            return apology("Username is required", 400)
        elif not request.form.get("password"):
            return apology("password is required", 400)
        elif not request.form.get("confirmation"):
            return apology("You must confirm your password", 400)
        elif request.form.get("password") != request.form.get("confirmation"):
            return apology("Password doesn't match", 400)

        # search database for username
        rows = db.execute("SELECT * FROM users WHERE username = ?",
                          request.form.get("username"))

        # checking for duplicates
        if len(rows) != 0:
            return apology("Username already exists", 400)

        # register new valid user
        db.execute("INSERT INTO users(username, hash) VALUES (?, ?)", request.form.get(
            "username"), generate_password_hash(request.form.get("password")))

        # search for the newly register user
        rows = db.execute("SELECT * FROM users WHERE username = ?",
                          request.form.get("username"))

        # create a new session for user
        session["user_id"] = rows[0]["id"]

        # back to home
        return redirect("/")
    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    # stocks the user currently owns
    stocks = db.execute("""SELECT symbol, SUM(shares) AS shares FROM transactions
                           WHERE user_id = ? GROUP BY symbol HAVING SUM(shares) > 0""",
                        session["user_id"])

    if request.method == "POST":
        symbol = request.form.get("symbol")
        shares = request.form.get("shares", "")

        # validate input
        if not symbol:
            return apology("Select a stock", 400)
        if not shares.isdecimal() or int(shares) <= 0:
            return apology("Shares must be a positive integer", 400)
        shares = int(shares)

        # check ownership
        owned = 0
        for stock in stocks:
            if stock["symbol"] == symbol:
                owned = stock["shares"]
        if shares > owned:
            return apology("Not enough shares", 400)

        quote = lookup(symbol)
        if quote is None:
            return apology("Invalid symbol", 400)

        # record the sale and add the cash
        db.execute("INSERT INTO transactions (user_id, symbol, shares, price) VALUES (?, ?, ?, ?)",
                   session["user_id"], symbol, -shares, quote["price"])
        db.execute("UPDATE users SET cash = cash + ? WHERE id = ?",
                   quote["price"] * shares, session["user_id"])

        flash("Sold!")
        return redirect("/")

    # add company names for the dropdown
    for stock in stocks:
        quote = lookup(stock["symbol"])
        stock["name"] = quote["name"] if quote else ""

    return render_template("sell.html", stocks=stocks)
