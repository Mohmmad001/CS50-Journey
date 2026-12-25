-- Keep a log of any SQL queries you execute as you solve the mystery.

-- find crime scene description
SELECT description FROM  crime_scene_reports WHERE month = 7 AND day = 28 AND street = 'Humphrey Street';

-- notes:
-- theft took place on July 28, 2024 and that it took place on Humphrey Street.
-- stole it at 10:15.
-- the wittnesses mentions the bakery.
-- Littering took place at 16:36. No known witnesses.


-- know what activity was happening the day and the exact time  of stealing the duck
SELECT activity FROM bakery_security_logs WHERE month = 7 AND day = 28 AND  hour = 10 AND minute = 15 AND year = 2024;

-- notes:
-- no activity was happening (intersting).
-- suspect who enter before 10:15.

-- looking for information from interviews
SELECT * FROM interviews WHERE year = 2024 AND month = 7 AND day = 28 AND transcript LIKE '%bakery%';

-- notes:
-- whithin ten minutes the theft left the bakery.
-- one of the interviwee regonized the face of the theft earlier the morning of the crime day.
-- he was walking by the ATM on Leggett Street and saw the thief there withdrawing some money.
-- the theif plan was planning to take the earliest flight out of Fiftyville tomorrow.
-- The thief then asked the person on the other end of the phone to purchase the flight ticket and the duration was less than minute.

-- looking for license plate that were before 10:35 (consider the the theft left bakery within ten minutes)
SELECT license_plate FROM bakery_security_logs WHERE year = 2024 AND month = 7 AND day = 28 and hour = 10 and minute <=35;

-- note:
-- list of suspected license_plate
-- R3G7486       | | 13FNH73       | | 5P2BI95       | | 94KL13X       | | 6P58WS2       | | 4328GD8       |
--| G412CB7       | | L93JTIZ       | | 322W7JE       | | 0NTHK55       | | 1106N58


--------------------------------------------------------------------------------------------------------------------------------------

-- loking for the atm transaction
SELECT * FROM atm_transactions WHERE month = 7 AND day = 28 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw';
-- notes:
-- not very intersting information except we can know the bank account number


-- searching for bank accounts in order to know the person id
SELECT person_id FROM bank_accounts WHERE account_number IN (SELECT account_number FROM atm_transactions WHERE month = 7 AND day = 28 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw');

-- notes:
-- nothing new (until now)

-- looking for suspected people information
SELECT * FROM people WHERE id IN
(SELECT person_id FROM bank_accounts WHERE account_number IN
(SELECT account_number FROM atm_transactions WHERE month = 7 AND day = 28 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw'));

-- notes:
-- found essintial information (name , phone number , passport number , license plate)


-- comparing the new license plate with the suspect old license plate
SELECT * FROM people WHERE license_plate IN
(SELECT license_plate FROM bakery_security_logs WHERE year = 2024 AND month = 7 AND day = 28 and hour = 10 and minute <=35 AND license_plate IN
 (SELECT license_plate FROM people WHERE id IN (SELECT person_id FROM bank_accounts WHERE account_number IN
  (SELECT account_number FROM atm_transactions WHERE month = 7 AND day = 28 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw'))));

-- notes:
-- 5 people there license plate match the suspect license plate
-- Iman , taylor , luca , diana , bruce


-----------------------------------------------------------------------

-- check the phone calls of each suspect that spent less than minute  duration (infromation taken from the interviwes) and has the phone number of one of  the 5 suspect people
SELECT * FROM phone_calls WHERE month = 7 AND day = 28 AND  duration < 60 AND caller IN ('(829) 555-5269' , '(286) 555-6063' , '(389) 555-5198' , '(770) 555-1861' , '(367) 555-5533');

-- know who are the people who call and the spent less than one minute duration(possible theift)
SELECT * FROM people WHERE phone_number IN (SELECT caller FROM phone_calls WHERE month = 7 AND day = 28 AND  duration < 60 AND caller IN ('(829) 555-5269' , '(286) 555-6063' , '(389) 555-5198' , '(770) 555-1861' , '(367) 555-5533'));

-- know who are the people who recived that call and spent less than one mintue (possible theif accomplice)
SELECT * FROM people WHERE phone_number IN (SELECT receiver FROM phone_calls WHERE month = 7 AND day = 28 AND  duration < 60 AND caller IN ('(829) 555-5269' , '(286) 555-6063' , '(389) 555-5198' , '(770) 555-1861' , '(367) 555-5533'));

-- notes:

-- we have 3 possible thef's

-- Taylor WHO called James
-- Diana WHO called philip
-- Bruce WHO called Robin (Do not have a passport_number)

-- and 3 possible thief’s accomplice

-- James
-- Philip
-- Robin (Do not have a passport_number)

-----------------------------------
-- find information about ariports in fiftyville city
 SELECT * FROM airports WHERE city = 'Fiftyville';

 -- notes
 -- the id of the fiftyville regional ariport is 8

 -- find flight information after one day (the tommorw of 28 july)
 SELECT * FROM flights WHERE month = 7 AND day = 29 AND origin_airport_id = 8;

 -- notes:
 -- there was five filght that day
 -- the earliet flight was in 8:20
 -- the destination air port id is 4
 -- flight id 36


-- know what is the destination of the earliest flight
SELECT * FROM airports WHERE id = 4;

--notes
-- they are going to New York City

 -- find the passengners passport
SELECT * FROM people WHERE passport_number IN (SELECT passport_number FROM passengers WHERE flight_id = 36);

 -- notes:
 -- between three suspects (Taylor , Diana , Bruce) , Taylor and Bruce were in the flight
 -- Taylor or bruce is the thift
 -- Since Taylor called James (who has a passport), Taylor could have taken a flight but did not.
 -- On the other hand, Bruce called Robin (who does not have a passport and cannot take a flight).
 -- This means Bruce needed Robin to buy the ticket for him, making Bruce the thief and Robin the accomplice.

 -- the final conclusion :
 -- the theift is Bruce
 -- the theift accomplice is Robin

















