# Started on June 07, 2023 (only copying information and hints from assignment text)
# Since the task was so overwhelming, I procrastinated and fell off for 2 months
# Restarted on August 08-09 and finally finished on August 15-17, 2023 :)

import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from tempfile import mkdtemp
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Configures Jinja with a custom “filter,” usd, a function (defined in helpers.py) that will make it easier to format values as USD
app.jinja_env.filters["usd"] = usd

# Configures Flask to store sessions on the local filesystem (i.e., disk) as opposed to storing them inside of (digitally signed) cookies, which is the default in Flask
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configures CS50’s SQL module to use finance.db
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    # Disables caching of responses (provided you’re in debugging mode, which you are by default in your code50 codespace), lets you make a change to some file but your browser not notice
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/register", methods=["GET", "POST"])
def register():
    """TODO ONE: Allow users to register with username and password combination"""

    # Forget any user_id
    session.clear()

    # When form is submitted via POST, check for possible errors
    if request.method == "POST":

        # Check if username was submitted and not left blank
        # Data from e.g. the HTML form <input name="password" can be accessed in Python via request.form.get("password")
        if not request.form.get("username"):
            return apology("Please enter a username", 400)
        # Check if password was submitted and not left blank
        elif not request.form.get("password"):
            return apology("Please enter a password", 400)
        # Check if password confirmation was submitted
        elif not request.form.get("confirmation"):
            return apology("Please confirm password", 400)
        # If password and password confirmation do not match, return an apology
        elif request.form.get("password") != request.form.get("confirmation"):
            return apology("Passwords do not match", 400)

        # Query database for username. Use db.execute (from CS50’s library) to query finance.db
        username_list = db.execute("SELECT * FROM users WHERE username = ?", request.form.get("username"))

        # If username is already taken, return an apology
        if len(username_list) == 1:
            return apology("Username is already taken.", 400)

        # If no errors, we can move on to entering the user into the "users" database table
        # But before we do that, we need to make sure to never store plain text passwords in a database
        # To prevent that, we want to hash the user’s password with generate_password_hash (https://werkzeug.palletsprojects.com/en/2.3.x/utils/)
        # Once this is done, we can store the username together with the hash of the password in the database
        # Use db.execute to INSERT a new line into the database table of choice, consisting of the new username and hashed password
        db.execute("INSERT INTO users (username, hash) VALUES (?, ?)", request.form.get("username"), generate_password_hash(request.form.get("password")))

        # Once you’ve implemented register correctly, we should be able to register for an account and log in (since login/logout already work)
        # And we should be able to see our newly added rows in the database via sqlite3

        # Redirect to home page (Note: This will not work until index.html is implemented)
        return redirect("/")

    # When requested via GET, display a registration form where user can register for an account
    # User reached route via GET (as by clicking a link or via a redirect)
    else:
        return render_template("register.html")


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":

        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("Must provide a username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("Must provide a password", 403)

        # Query database for username
        # Uses db.execute (from CS50’s library) to query finance.db
        rows = db.execute("SELECT * FROM users WHERE username = ?", request.form.get("username"))

        # Ensure username exists and password is correct
        # Uses check_password_hash to compare hashes of users’ passwords
        if len(rows) != 1 or not check_password_hash(rows[0]["hash"], request.form.get("password")):
            return apology("Invalid username and/or password", 403)

        # Remember which user has logged in by storing his or her user_id, an INTEGER, in session
        # That way, any of this file’s routes can check which user, if any, is logged in
        session["user_id"] = rows[0]["id"]

        # Once the user has successfully logged in, login will redirect to "/", redirecting the user to the home page

        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    # Simply clears session, effectively logging a user out
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """TODO TWO: Allow users to get a stock quote to look up a stock’s current price"""

    # Odds are you’ll want to create two new templates (e.g., quote.html and quoted.html)

    # Handling what happens When a form is submitted via POST
    if request.method == "POST":

        # Make sure symbol field was not left empty
        if not request.form.get("symbol"):
            return apology("Please provide stock symbol", 400)

        # Get form data
        symbol = request.form.get("symbol").upper()

        # Lookup the stock symbol by calling the lookup function and display the results
        # The lookup function returns a dictionary "quote" including name, price and symbol
        quote = lookup(symbol)

        # If symbol is valid, the lookup function does not return "None"
        if quote != None:
            return render_template("quoted.html", name=quote["name"], price=quote["price"])

        # If symbol is invalid
        else:
            return apology("Stock symbol does not exist", 400)

    # When requested via GET, display a form to request a stock quote (i.e. quote.html)
    else:
        return render_template("quote.html")


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """TODO THREE: Enable user to buy shares of stocks"""

    # Handle what happens when a form is submitted via POST
    if request.method == "POST":

        # Get form data
        shares_to_buy = request.form.get("shares")
        symbol_to_buy = request.form.get("symbol").upper()

        # Check for valid inputs:
        # Make sure field for shares is filed out and not left blank
        if not shares_to_buy:
            return apology("Please enter the number of shares to be purchased", 400)
        # Make sure field for shares contains a number
        elif shares_to_buy.isdigit() == False:
            return apology("Please enter a number for the shares to be purchased", 400)
        # Make sure number is bigger than 0
        elif int(shares_to_buy) < 1:
            return apology("Please enter a number bigger than 0 for the number of shares to be purchased", 400)
        # Make sure stock symbol was submitted and not left blank
        elif not symbol_to_buy:
            # Render an apology if input for symbol is blank
            return apology("Please enter a stock symbol", 400)
        # Submitted stock symbol must be valid
        elif lookup(symbol_to_buy) == None:
            # Render an apology if the symbol does not exist (as per the return value of lookup)
            return apology("Provided stock symbol is not valid", 400)

        # Now let's build out the stock buying part
        # Odds are you’ll want to call lookup to look up a stock’s current price
        price = lookup(symbol_to_buy)["price"]
        shares_to_buy = int(request.form.get("shares"))
        total_buy_amount = price * shares_to_buy

        # Odds are you’ll want to SELECT how much cash the user currently has in the "users" table
        # Adding [0]["cash"] at the end isolates the number out of the 1 row table and makes it usable
        current_cash = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])[0]["cash"]

        # Make sure user has enough cash to afford the stock
        if current_cash < total_buy_amount:
            # If the user cannot afford the number of shares at the current price, render an apology without completing a purchase
            return apology("Insufficient funds for this transaction", 400)

        # Update cash to reflect purchased stock
        db.execute("UPDATE users SET cash = ? WHERE id = ?", current_cash-total_buy_amount, session["user_id"])

        """
        In SQL(!), add one or more new tables to finance.db via which to keep track of the purchase via CREATE TABLE
        Going via db.execute["CREATE TABLE ...") is wrong because we have to update within SQL (sqlite3 finance.db)
        Store enough information to know who bought what at what price and when (also use appropriate SQLite types)

        CREATE TABLE transactions (
            transaction_id INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,
            user_id INTEGER NOT NULL,
            symbol TEXT NOT NULL,
            price NUMERIC NOT NULL,
            shares INTEGER NOT NULL,
            timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
            FOREIGN KEY (user_id) REFERENCES users(id)
        );

        The originally provided table "users" has the following columns: id, username, hash, cash

        """

        # Update users table by adding stock to portfolio
        # Run SQL statement on database to purchase stock
        db.execute("INSERT INTO transactions (user_id, symbol, price, shares) VALUES (?, ?, ?, ?)", session["user_id"], symbol_to_buy, price, shares_to_buy)

        # Layout.html includes support for Flask’s message flashing so that you can relay messages from one route to another for the user to see
        flash(f"Successfully purchased {shares_to_buy} shares of {symbol_to_buy} for a total of USD {total_buy_amount}!")

        # Upon completion, redirect the user to the home page
        return redirect("/")

    # When requested via GET, display form to buy a stock
    else:
        # I received internal server "type errors" all the time. Apparently, the view function did not return a valid reponse
        # Problem was that I forgot the word "return" here. A function needs to return something in every case that is brought up
        return render_template("buy.html")


@app.route("/")
# Notice how most routes are “decorated” with @login_required (a function defined in helpers.py)
# That decorator ensures that, if a user tries to visit any of those routes, they will first be redirected to login so as to log in
@login_required
def index():
    """TODO FOUR: Show portfolio of stocks"""

    # Get user's stocks and shares
    # Odds are you’ll want to execute multiple SELECTs. You might find GROUP BY, HAVING, SUM and/or WHERE of interest
    # The AS command is used to rename a column or table with an alias that exists for the duration of the query
    # The WHERE clause is used to filter the records from the table based on the specified condition
    # The HAVING clause is used to filter record from the groups based on the specified condition
    stocks = db.execute("SELECT symbol, SUM(shares) as total_shares FROM transactions WHERE user_id = ? GROUP BY symbol HAVING total_shares > 0", session["user_id"])

    # Get user's cash balance
    cash = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])[0]["cash"]

    # Initialize variables for total sum values
    total_value = 0
    grand_total = 0

    # Iterate over stocks and add up all total stock values
    # We normalize everything to stocks so that we can easily refer to the values from the index.html file
    for stock in stocks:
        # Odds are you’ll want to call lookup for each stock
        quote = lookup(stock["symbol"])
        # In order to get the following values displayed in proper USD format (with cents listed to two decimal places),
        # we will use the usd filter in our Jinja templates (printing values as {{ value | usd }} instead of {{ value }}
        stock["price"] = quote["price"]
        stock["value"] = stock["price"] * stock["total_shares"]
        total_value += stock["value"]

    grand_total = cash + total_value

    return render_template("index.html", stocks=stocks, cash=cash, total_value=total_value, grand_total=grand_total)


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """TODO FIVE: Complete the implementation of sell in such a way that it enables a user to sell shares of their owned stocks"""

    # Get user's stocks and shares
    stocks = db.execute("SELECT symbol, SUM(shares) as total_shares FROM transactions WHERE user_id = ? GROUP BY symbol HAVING total_shares > 0", session["user_id"])

    if request.method == "POST":

        # Get form data
        symbol_to_sell = request.form.get("symbol").upper()
        shares_to_sell = request.form.get("shares")

        # Check for correct inputs in sell.html
        # Render an apology if the user fails to select a stock
        if not symbol_to_sell:
            return apology("Please select a stock symbol to sell", 400)
        # Render an apology if the user fails to select number of stocks to sell
        elif not shares_to_sell:
            return apology("Please specify number of stocks to sell", 400)
        # Make sure field for shares contains a number
        elif shares_to_sell.isdigit() == False:
            return apology("Please enter a number for the shares to be sold", 400)
        # Render an apology if the input is not a positive integer
        elif int(shares_to_sell) < 1:
            return apology("Please enter a number bigger than 0 for the number of shares to be sold", 400)

        shares_to_sell = int(shares_to_sell)

        for stock in stocks:
            if stock["symbol"] == symbol_to_sell:
                if stock["total_shares"] < shares_to_sell:
                    # Render an apology if the user does not own that many shares of the stock
                    # Render an apology if the user (somehow, once submitted) does not own any shares of that stock --> I don't understand what that's supposed to mean
                    return apology("Not enough shares in portfolio to sell")

        # Get quote
        quote = lookup(symbol_to_sell)
        if quote == None:
            return apology("Specified symbol was not found")
        price = quote["price"]
        total_sell_amount = shares_to_sell * price

        # Now let's build out the stock selling part
        # Update cash in table to reflect purchased stock
        current_cash = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])[0]["cash"]
        db.execute("UPDATE users SET cash = ? WHERE id = ?", current_cash+total_sell_amount, session["user_id"])

        # Update users table by adding negative stock in history and hence removing it from the portfolio (which sums up all values)
        db.execute("INSERT INTO transactions (user_id, symbol, price, shares) VALUES (?, ?, ?, ?)", session["user_id"], symbol_to_sell, price, -shares_to_sell)

        # Layout.html includes support for Flask’s message flashing so that you can relay messages from one route to another for the user to see
        flash(f"Successfully sold {shares_to_sell} shares of {symbol_to_sell} for a total of USD {total_sell_amount}!")

        # Upon completion, redirect the user to the home page
        return redirect("/")

    else:
        return render_template("sell.html", stocks=stocks)


@app.route("/history")
@login_required
def history():
    """TODO SIX: Display an HTML table with the history of all of a user’s transactions ever, listing row by row each and every buy and every sell"""

    # Query database for all transactions, ordered by timestamp
    transactions = db.execute("SELECT * FROM transactions WHERE user_id = :user_id ORDER BY timestamp DESC", user_id=session["user_id"])

    return render_template("history.html", transactions=transactions)


@app.route("/changepass", methods=["GET", "POST"])
@login_required
def changepass():
    """TODO SEVEN: Implement at least one personal touch of comparable scope (e.g. allow users to change their passwords)"""

    # When form is submitted via POST, check for possible errors
    if request.method == "POST":

        # Check if new password was submitted and not left blank
        if not request.form.get("new_password"):
            return apology("Please enter new password.", 400)
        # Check if password confirmation was submitted and not left blank
        elif not request.form.get("confirmation"):
            return apology("Please confirm new password.", 400)
        # If new password and new password confirmation do not match, return an apology
        elif request.form.get("new_password") != request.form.get("confirmation"):
            return apology("New passwords do not match.", 400)

        # Update/overwrite old password's hash in "users" table with the new password's hash
        db.execute("UPDATE users SET hash = ? WHERE id = ?", generate_password_hash(request.form.get("new_password")), session["user_id"])

        flash(f"Password successfully changed!")

        # Logout
        return redirect("/")

    # When requested via GET, display a registration form, where user can register for an account
    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("changepass.html")


"""
It is reasonable to look at the staff’s HTML and CSS at https://finance.cs50.net/
Login: abcdef
PW: abcdef

Exit sqlite3: "Strg + D" or ".exit"
Exit Flask: "Strg + C"

"""