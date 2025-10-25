import csv
import datetime
import pytz
import requests
import subprocess
import urllib
import uuid

from flask import redirect, render_template, session
from functools import wraps


def apology(message, code=400):
    """Render message as an apology to user"""
    # Ultimately renders a template, apology.html
    # It also happens to define within itself another function, escape, that it simply uses to replace special characters in apologies
    # By defining escape inside of apology, we’ve scoped the former (escape) to the latter (apology) alone; no other functions will be able (or need) to call it
    def escape(s):
        """
        Escape special characters
        https://github.com/jacebrowning/memegen#special-characters
        """
        for old, new in [("-", "--"), (" ", "-"), ("_", "__"), ("?", "~q"),
                         ("%", "~p"), ("#", "~h"), ("/", "~s"), ("\"", "''")]:
            s = s.replace(old, new)
        return s
    return render_template("apology.html", top=code, bottom=escape(message)), code


def login_required(f):
    """
    Decorate routes to require login
    http://flask.pocoo.org/docs/0.12/patterns/viewdecorators/
    """
    @wraps(f)
    def decorated_function(*args, **kwargs):
        if session.get("user_id") is None:
            return redirect("/login")
        return f(*args, **kwargs)
    # If you’ve ever wondered how a function can return another function, here’s an example
    return decorated_function


def lookup(symbol):
    """Look up quote for symbol"""
    # Given a symbol (e.g., NFLX), returns a stock quote for a company in the form of a dict with three keys: name,
    # whose value is a str, the name of the company; price, whose value is a float; and symbol, whose value is a str,
    # an uppercase version of a stock’s symbol, irrespective of how that symbol was capitalized when initially passed in
    # Note: Due to some changes in the distribution code, the company “name” will actually be displayed as its symbol
    # This is due to a limitation of the API we’ve changed to. Nothing to worry about!

    # Prepare API request
    symbol = symbol.upper()
    end = datetime.datetime.now(pytz.timezone("US/Eastern"))
    start = end - datetime.timedelta(days=7)

    # Yahoo Finance API
    url = (
        f"https://query1.finance.yahoo.com/v7/finance/download/{urllib.parse.quote_plus(symbol)}"
        f"?period1={int(start.timestamp())}"
        f"&period2={int(end.timestamp())}"
        f"&interval=1d&events=history&includeAdjustedClose=true"
    )

    # Query API
    try:
        response = requests.get(url, cookies={"session": str(uuid.uuid4())}, headers={"User-Agent": "python-requests", "Accept": "*/*"})
        response.raise_for_status()

        # CSV header: Date,Open,High,Low,Close,Adj Close,Volume
        quotes = list(csv.DictReader(response.content.decode("utf-8").splitlines()))
        quotes.reverse()
        price = round(float(quotes[0]["Adj Close"]), 2)
        return {
            "name": symbol,
            "price": price,
            "symbol": symbol
        }
    except (requests.RequestException, ValueError, KeyError, IndexError):
        return None


def usd(value):
    """Format value as USD"""
    # Simply formats a float as USD
    # 1234.56 is formatted as $1,234.56
    return f"${value:,.2f}"
