-- Keep a log of any SQL queries you execute as you solve the mystery.

-- Check table crime_scene_reports
SELECT * FROM crime_scene_reports

-- Find crime scene reports from day of theft
SELECT * FROM crime_scene_reports WHERE year = 2024 AND month = 7 AND day = 28;

-- Find interview transcripts that includes bakery
SELECT * FROM interviews WHERE transcripts LIKE "%bakery%";

-- Find name of people with licens plates from bakery in theft timeframe
SELECT name FROM people WHERE license_plate IN (SELECT license_plate FROM bakery_security_logs WHERE year = 2024 AND month = 7 AND day = 28 AND hour = 10 AND minute >=15 and activity = "exit");

-- Find people using ATM
SELECT name FROM people WHERE id IN (SELECT person_id FROM bank_accounts WHERE account_number IN (SELECT account_number FROM atm_transactions WHERE year = 2024 AND day = 28 AND month = 7 AND atm_location = "Leggett Street" AND transaction_type = "withdraw"));

-- Find CALLER (thief) talking on phone under 1 minute
SELECT name FROM people WHERE phone_number IN (SELECT caller FROM phone_calls WHERE year = 2024 AND day = 28 AND month = 7 AND duration < 60);

-- Find RECEIVER (ACCOMPLICE) talking on phone under 1 minute
SELECT name FROM people WHERE phone_number IN (SELECT receiver FROM phone_calls WHERE year = 2024 AND day = 28 AND month = 7 AND duration < 60);

-- Find fifyville airport id
SELECT * FROM airports;

-- Find flight id of earliest flights from Fiftyville day after crime
SELECT * FROM flights WHERE origin_airport_id = "8" AND year = 2024 AND day = 29 AND month = 7 ORDER BY hour,minute ASC;

-- Passengers on flight 36
SELECT name, passport_number FROM people WHERE passport_number IN (SELECT passport_number FROM passengers WHERE flight_id = 36);


-- Phone calls Caller Name and Receiver Name
SELECT cal.name as caller_name, rec.name as receiver_name FROM phone_calls JOIN people AS rec ON rec.phone_number = receiver, people AS cal ON cal.phone_number = caller WHERE year = 2024 AND day = 28 AND month = 7 AND duration < 60;
