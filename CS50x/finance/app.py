import os
import datetime

from werkzeug.security import check_password_hash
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
    index = db.execute("SELECT * FROM shares WHERE user_id = ? ", session["user_id"])

    cash = db.execute("SELECT cash FROM users WHERE id = ? ", session["user_id"])
    if len(cash) == 0:
        return redirect("/login")
    cash = cash[0]["cash"]

    totals = []
    the_total_value = cash

    for inde in index:
        price = lookup(inde["symbol"])["price"]
        number_of_shares = db.execute(
            "SELECT shares FROM shares WHERE user_id = ? AND symbol = ? ", session["user_id"], inde["symbol"])
        number_of_shares = number_of_shares[0]["shares"]
        total = price * number_of_shares
        totals.append(total)
        the_total_value += total
    zipped_data = zip(index, totals)
    return render_template("index.html", zipped_data=zipped_data, cash=cash, total_value=the_total_value)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""

    if request.method == "POST":
        symbol = request.form.get("symbol")
        try:
            number_of_shares = int(request.form.get("shares"))
        except:
            return apology("error in number of shares")

        if number_of_shares < 1:
            return apology("error in number of shares")

        if symbol == "":
            return apology("sorry , can not find symbol")
        quote = lookup(symbol)
        if quote is None:
            return apology("sorry , can not find symbol")

        current_cash = db.execute("SELECT cash FROM users WHERE id = ? ", session["user_id"])
        current_cash = current_cash[0]['cash']

        updated_cash = current_cash - (number_of_shares*quote["price"])

        price = lookup(quote["symbol"])["price"]

        if updated_cash < 0:
            return apology("sorry , you dont have enough money")

        elif updated_cash >= 0:
            db.execute("UPDATE users SET cash =  ?  WHERE id = ?",
                       updated_cash, session["user_id"])
            check = db.execute(
                "SELECT shares FROM shares WHERE user_id = ? AND symbol = ?", session["user_id"], symbol)
            if len(check) == 0:
                db.execute("INSERT INTO shares (user_id , symbol , shares ,price ) VALUES (? , ?, ? ,?)", session["user_id"],
                           symbol, number_of_shares, price)

            else:
                last_shares = db.execute(
                    "SELECT shares FROM shares WHERE user_id = ? AND symbol = ?", session["user_id"], symbol)
                shares = last_shares[0]['shares'] + number_of_shares
                db.execute("UPDATE shares SET shares =  ?  WHERE symbol = ? AND user_id = ?",
                           shares, symbol,session["user_id"])

            db.execute("INSERT INTO history (user_id , symbol , shares ,price, date ) VALUES (? , ?, ? ,? ,?)", session["user_id"],
                       symbol, number_of_shares, price, datetime.datetime.now())
            return redirect("/")

    return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""

    history = db.execute("SELECT * FROM history WHERE user_id = ? ", session["user_id"])
    return render_template("history.html", history=history)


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
            "SELECT * FROM users WHERE username = ?", request.form.get("username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
                rows[0]["hash"], request.form.get("password")):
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
    """Get stock quote"""

    if request.method == "POST":
        symbol = request.form.get("symbol")
        if symbol == "":
            return apology("sorry , can not find symbol")
        quote = lookup(symbol)
        if quote is None:
            return apology("sorry , can not find symbol")
        return render_template("quoted.html", quote=quote)
    return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""

    if request.method == "POST":

        if request.form.get("password") != request.form.get("confirmation"):
            return apology("Error! , wrong conformation in password")

        if request.form.get("password") == "":
            return apology("Error! , you must fill all the information", 400)

        if request.form.get("confirmation") == "":
            return apology("Error! , you must fill all the information", 400)

        if request.form.get("username") == "":
            return apology("Error! , you must fill all the information", 400)

        rows1 = db.execute("SELECT * FROM users WHERE username = ?",
                           request.form.get("username"))

        if len(rows1) > 0:
            return apology("sorry! , the username is already taken")

        hashed_password = generate_password_hash(request.form.get("password"))
        db.execute("INSERT INTO users (username, hash) VALUES (?, ?)",
                   request.form.get("username"), hashed_password)

        return redirect("/")
    return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""

    if request.method == "POST":

        rows = db.execute("SELECT symbol FROM shares WHERE user_id = ? ", session["user_id"])

        symbols = []

        for row in rows:
            symbol = row["symbol"]
            symbols.append(symbol)


        symbols1 = request.form.get("symbol")
        if not symbols1:
           return apology("Please select a stock symbol")

        symbols1 = symbols1.strip()
        if symbols1 is None :
            return apology("Please select a stock symbol")
        quote = lookup(symbols1)

        number_of_shares = db.execute(
            "SELECT shares FROM shares WHERE user_id = ?  AND symbol =?", session["user_id"], symbols1)
        print(number_of_shares)
        if not number_of_shares:
            return apology("you dont have shares")

        number_of_shares = number_of_shares[0]["shares"]

        number_of_shares = int(number_of_shares)

        check = request.form.get("shares")
        if not check:
           return apology("Please enter the number of shares")
        check = int(check)
        if (check > number_of_shares):
            return apology("sorry! , you dont have all these shares")

        number_of_shares = number_of_shares - check
        current_cash = db.execute("SELECT cash FROM users WHERE id = ? ", session["user_id"])
        current_cash = current_cash[0]['cash']

        updated_cash = current_cash + (check*quote["price"])
        db.execute("UPDATE users SET cash =  ?  WHERE id = ? ",
                   updated_cash, session["user_id"])
        if number_of_shares == 0:
            db.execute("DELETE FROM shares WHERE user_id = ? AND symbol = ?",
                       session["user_id"], symbols1)

        elif number_of_shares > 0:
            db.execute("UPDATE shares SET shares =  ? WHERE symbol = ? AND user_id = ?",
                       number_of_shares, symbols1 ,session["user_id"])

        db.execute("INSERT INTO history (user_id , symbol , shares ,price, date ) VALUES (? , ?, ? ,?, ?)", session["user_id"],
                   symbols1, -check, quote["price"], datetime.datetime.now())

        return redirect("/")

    else:
        rows = db.execute("SELECT symbol FROM shares WHERE user_id = ? ", session["user_id"])
        symbols = []
        for row in rows:
            symbol = row["symbol"]
            symbols.append(symbol)
        return render_template("sell.html", symbols=symbols)


@app.route("/password", methods=["GET", "POST"])
@login_required
def password():

     if request.method == "POST":
         current_password = request.form.get("current_password")

         pre_password = db.execute("SELECT hash FROM users WHERE id = ?", session["user_id"])[0]["hash"]

         if not check_password_hash(pre_password, current_password):
            return apology("this is not your current password")

         new_password =  request.form.get("new_password")
         confirm_password = request.form.get("confirm_password")

         if new_password != confirm_password:
             return apology("wrong in confirm the new password")

         new_password = generate_password_hash(new_password)
         db.execute("UPDATE users SET hash =  ? WHERE id = ?",
                       new_password ,session["user_id"])

         return redirect("/login")

     return render_template("password.html")
