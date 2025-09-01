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
    user_id = session.get("user_id")
    user_cash = float(db.execute(
        "SELECT sum(cash) as cash FROM users where id = ?", user_id)[0].get("cash"))
    portfolio = db.execute(
        "SELECT * FROM (SELECT symbol, SUM(amount) as invested, SUM(quantity) as quantity FROM transactions WHERE user_id = ? GROUP BY symbol) WHERE quantity > 0", user_id)

    total_valuation = 0

    for row in portfolio:
        current_value = lookup(row.get("symbol")).get("price")
        shares = row.get("quantity")

        row.update({"current_price": current_value})
        row.update({"valuation": float(current_value)*shares})
        total_valuation += (float(current_value)*shares)

    return render_template("/index.html", portfolio=portfolio, cash=usd(user_cash), grand_total=usd(total_valuation))


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol")

        try:
            shares = int(request.form.get("shares"))
        except ValueError:
            return apology("Not valid integer")

        #   Validate user input
        if not symbol:
            return apology("No symbol")
        if shares < 0:
            return apology("Shares not positive integer")

        #   Lookup ticker
        t = lookup(symbol)
        if not t:
            return apology("Not valid symbol")

        share_price = int(t.get("price"))

        #   Check user deposit amnt
        user_id = session.get("user_id")
        user_cash = float(db.execute(
            "SELECT sum(cash) as cash FROM users where id = ?", user_id)[0].get("cash"))
        transaction_amount = share_price * shares
        updated_cash = user_cash - transaction_amount

        if transaction_amount > user_cash:
            return apology("No enough cash")
        else:
            try:
                db.execute("INSERT INTO transactions (datetime, user_id, symbol, quantity, price, amount, type) VALUES (datetime('now'),?,?,?,?,?,?)",
                           user_id, symbol, shares, share_price, transaction_amount, "buy")
                db.execute("UPDATE users SET cash = ? WHERE id = ?", updated_cash, user_id)
            except:
                return apology("Something went wrong")
            # Send to homepage after completion
            return redirect("/", code=302)
    else:
        return render_template("/buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    user_id = session.get("user_id")
    history = db.execute(
        'SELECT user_id, symbol, quantity, printf("%.2f",price) as price, printf("%.2f",amount) as amount, type, datetime FROM transactions WHERE user_id = ?', user_id)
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
    if request.method == "POST":
        try:
            response = lookup(request.form.get("symbol"))
        except Exception as e:
            return apology("Exception from API")

        if response:
            name = response.get("name")
            price = response.get("price")
            symbol = response.get("symbol")

            return render_template("/quoted.html", name=name, price=usd(price), symbol=symbol)
        else:
            return apology("No ticker")

    else:
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    if request.method == "POST":
        name = request.form.get("username")
        pw = request.form.get("password")
        conf = request.form.get("confirmation")

        if not name:
            return apology("No Name")
        if not pw or pw != conf:
            return apology("Passwords does not match OR left blank")

        existing_names = db.execute("SELECT username FROM users")

        for row in existing_names:
            if row.get("username") == name:
                return apology("Name already exists")

        else:
            pw_hash = generate_password_hash(pw)
            try:
                db.execute("INSERT INTO users (username, hash) VALUES(?,?)", name, pw_hash)
                return render_template("/login.html")
            except Exception as e:
                return apology(e)

    return render_template("register.html")
    # return apology("TODO")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    if request.method == "POST":
        user_id = session.get("user_id")
        symbol = request.form.get("symbol")
        sell_shares = request.form.get("shares")

        # Validate input not null
        if not sell_shares or not symbol:
            return apology("Shares or symbol cant be empty")

        try:
            sell_shares = int(request.form.get("shares"))
        except ValueError:
            return apology("Not valid integer")

        # Check if user has enough shares
        user_shares = db.execute(
            "SELECT SUM(quantity) as q FROM transactions where user_id = ? AND symbol = ?", user_id, symbol)[0].get("q")
        print(user_shares)
        if int(user_shares) < sell_shares:
            return apology("You do not have enough shares")

        trans_shares = sell_shares * -1
        current_value = lookup(symbol).get("price")
        transaction_amount = current_value * trans_shares

        # Record transaction
        db.execute("INSERT INTO transactions (datetime, user_id, symbol, quantity, price, amount, type) VALUES (datetime('now'),?,?,?,?,?,?)",
                   user_id, symbol, trans_shares, current_value, transaction_amount, "sell")
        db.execute("UPDATE users SET cash = cash + ? WHERE id = ?", transaction_amount*-1, user_id)

        # Redirect to home
        return redirect("/", code=302)

    else:
        user_id = session["user_id"]
        inventory = db.execute(
            "SELECT symbol, sum(quantity) as quantity FROM transactions where user_id = ? GROUP BY symbol HAVING sum(quantity) > 0", user_id)
        return render_template("sell.html", inventory=inventory)


@app.route("/account", methods=["GET", "POST"])
@login_required
def account():
    if request.method == "POST":
        user_id = session.get("user_id")
        if request.form.get("formtype") == "changepw":
            pw = request.form.get("password")
            conf = request.form.get("confirmation")
            if not pw or pw != conf:
                return apology("Passwords does not match OR left blank")
            else:
                pw_hash = generate_password_hash(pw)
                try:
                    db.execute("UPDATE users SET hash = ? WHERE id = ?", pw_hash, user_id)
                    return render_template("account.html", successmsg="Password Updated")
                except Exception as e:
                    return apology("test")

        elif request.form.get("formtype") == "addcash":
            amount = request.form.get("cash")
            if not (int(amount) > 0):
                return apology("Invalid amount")

            # Record cash in db
            db.execute("UPDATE users SET cash = cash + ? WHERE id = ?", amount, user_id)
            user_cash = float(db.execute(
                "SELECT sum(cash) as cash FROM users where id = ?", user_id)[0].get("cash"))
            return render_template("account.html", successmsg=f"Cash Added. Current amount: {user_cash}")
    else:
        return render_template("account.html", successmsg="")
