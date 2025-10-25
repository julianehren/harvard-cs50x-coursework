-- Done on June 2, 2023

-- Keep a log of any SQL queries you execute as you solve the mystery

-- Let's get an overview over the available tables

.table

-- Let's see how the recommended starting table of "crime_scene_reports" is structured

SELECT *
FROM crime_scene_reports
LIMIT 5;

-- Let's see the reports for the exact date, time and location of the crime

SELECT description
FROM crime_scene_reports
WHERE month = 7 AND day = 28 AND year = 2021 AND street = 'Humphrey Street';

-- The theft took place at 10:15am at Humphrey Street bakery
-- At that time three witnesses were present, each of their interviews transcripts mentions the bakery

-- Let's see where we can go with this information

.table

-- Let's see how the next most promising table of "interviews" is structured

SELECT *
FROM interviews
LIMIT 5;

-- Let's filter out all the interviews that mention the word "bakery"

SELECT *
FROM interviews
WHERE transcript LIKE '%bakery%' AND month >= 7 AND YEAR >= 2021;

-- Ruth: Within 10 minutes of theft, thief got in car in bakery parking lot and drove away          --> Check security cam footage for 10:15am-10:25am for leaving cars!
-- Eugene: Recognized the thief. Thief withdrew money at ATM on Leggett Street earlier this morning --> Check Leggett Street for up until 10:15am!
-- Raymond: Thief called someone when leaving the bakery around 10:15am for less than a minute      --> Check phone logs!
-- Raymond: Thief wanted to take earliest flight out of Fiftyville tomorrow (29 July 2021)          --> Check flight and destination!
-- Raymond: The other person was supposed to buy the flight ticket                                  --> Check ticket purchases, if possible!

-- Let's see again where we can go from here

.table

-- Let's see how the next most promising table of "phone_calls" is structured

SELECT *
FROM phone_calls
LIMIT 5;

-- Let's filter out all phone calls that happened on that day and that were shorter than one minute

SELECT *
FROM phone_calls
where day = 28 AND month = 7 AND year = 2021 AND duration <=60;

-- This yields multiple results, we still need more information

-- Let's get a list of all airports

SELECT *
FROM airports

-- Fiftyville Airport has ID "8" and abbreviation "CSF"

-- Let's see how the next most promising table of "flights" is structured

SELECT *
FROM flights
LIMIT 5;

-- Let's filter out the earliest possible flights from Fiftyville Airport on the target date

SELECT *
FROM flights
WHERE origin_airport_id = 8 AND day = 29 AND month = 7 AND year = 2021
ORDER BY hour, minute
LIMIT 3;

-- The earliest flight (ID 36) out of Fiftyville on 29 July 2021 is going to airport "4", which is LaGuardia Airport ("LGA") in New York City at 08:20am
-- Now we know which city the thief has fled to, yay!

-- Let's see how the next most promising table of "bank_accounts" is structured

SELECT *
FROM bank_accounts
LIMIT 5;

-- Unfortunately with this, we cannot yet gain any insights

-- Let's see again where we can go from here

.table

-- Let's see how the next most promising table of "bakery_security_logs" is structured

SELECT *
FROM bakery_security_logs
LIMIT 5;

-- Let's filter out the cars that have left the bakery parking lot at the time provided by the witnesses

SELECT *
FROM bakery_security_logs
WHERE day = 28 AND month = 7 and YEAR = 2021 AND hour = 10 AND minute >= 15 and minute <= 25;

-- A total of 8 cars left the bakery parking lot in the given timeframe
-- Unfortunately, it is not yet possible to determine the license plate of the suspect's car with this

-- Let's see again where we can go from here

.table

-- Let's see how the next most promising table of "atm_transactions" is structured

SELECT *
FROM atm_transactions
LIMIT 5;

-- Let's filter out all ATM withdrawals at Leggett Street on the day of the crime

SELECT *
FROM atm_transactions
WHERE transaction_type = 'withdraw' AND day = 28 AND month = 7 AND year = 2021 AND atm_location = 'Leggett Street';

-- This yields 8 results, which makes it impossible to clearly identify the thief via his account number just yet

-- Let's see again where we can go from here

.table

-- As a next step, let's maybe cross-check the passenger list with above the above phone call results

-- For this, let's first see how the table of "passengers" is structured

SELECT *
FROM passengers
LIMIT 5;

-- Let's filter out all passengers on flight 36

SELECT *
FROM passengers
WHERE flight_id = 36;

-- Again, this results in 8 results and 8 passport numbers respectively

-- Next, via their passport_numbers we can find out if one of the 8 passengers has a phone number that shows up in the filtered phone calls list

-- Let's see how the next, very important table of "people" is structured

SELECT *
FROM people
LIMIT 5;

-- Next we will have to start joining tables. To identify the correct shared keys, let's inspect via .schema

.schema

-- Let's search for a person whose phone number shows up on our filtered phone calls list, who was on flight 36 and also left the bakery parking lot after the crime

SELECT *
FROM people
JOIN phone_calls ON people.phone_number = phone_calls.caller
JOIN passengers ON people.passport_number = passengers.passport_number
JOIN bakery_security_logs ON people.license_plate = bakery_security_logs.license_plate
WHERE people.phone_number IN (
    SELECT caller
    FROM phone_calls
    where day = 28 AND month = 7 AND year = 2021 AND duration <=60)
AND people.passport_number IN (
    SELECT passport_number
    FROM passengers
    WHERE flight_id = 36)
AND people.license_plate IN (
    SELECT license_plate
    FROM bakery_security_logs
    WHERE day = 28 AND month = 7 and YEAR = 2021 AND hour = 10 AND minute >= 15 and minute <= 25 AND activity = 'exit');

-- Even this does not result in a clear result, yet. We still have a list of 3 suspects left (Sofia, Kelsey, Bruce)

-- Let's see if we can further narrow it down by incorporating the ATM withdrawal information

-- Let's see how the "bank_accounts" table is structured

SELECT *
FROM bank_accounts
LIMIT 5;

-- The bank accounts table has a person ID in it. We should be able to use this when cross verifying with our ATM withdrawal data

SELECT *
FROM atm_transactions
WHERE transaction_type = 'withdraw' AND day = 28 AND month = 7 AND year = 2021 AND atm_location = 'Leggett Street';

-- Alright, let's also join in both the "bank_accounts" and the "atm_transactions" table with our previous cross inspection

SELECT *
FROM people
JOIN phone_calls ON people.phone_number = phone_calls.caller
JOIN passengers ON people.passport_number = passengers.passport_number
JOIN bakery_security_logs ON people.license_plate = bakery_security_logs.license_plate
JOIN bank_accounts ON people.id = bank_accounts.person_id
JOIN atm_transactions ON bank_accounts.account_number = atm_transactions.account_number
WHERE people.phone_number IN (
    SELECT caller
    FROM phone_calls
    where day = 28 AND month = 7 AND year = 2021 AND duration <=60)
AND people.passport_number IN (
    SELECT passport_number
    FROM passengers
    WHERE flight_id = 36)
AND people.license_plate IN (
    SELECT license_plate
    FROM bakery_security_logs
    WHERE day = 28 AND month = 7 and YEAR = 2021 AND hour = 10 AND minute >= 15 and minute <= 25 AND activity = 'exit')
AND bank_accounts.account_number IN (
    SELECT bank_accounts.account_number
    FROM bank_accounts
    JOIN atm_transactions ON bank_accounts.account_number = atm_transactions.account_number
    WHERE transaction_type = 'withdraw' AND day = 28 AND month = 7 AND year = 2021 AND atm_location = 'Leggett Street');

-- The thief's name is "Bruce", yay!

-- Let's list all of Bruce's info

SELECT *
FROM people
WHERE name = 'Bruce';

-- Let's see who Bruce called after stealing the CS50 duck from the bakery

SELECT *
FROM people
WHERE phone_number = (
    SELECT receiver
    FROM people
    JOIN phone_calls ON phone_calls.caller = people.phone_number
    WHERE day = 28 AND month = 7 AND year = 2021 AND duration <=60 AND name = 'Bruce');

-- The thief's accomplice's name is Robin.