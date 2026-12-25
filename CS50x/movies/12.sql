SELECT title FROM movies JOIN stars ON movies.id = stars.movie_id JOIN stars AS brad ON brad.movie_id = movies.id WHERE stars.person_id IN ((SELECT id FROM people WHERE name = 'Jennifer Lawrence')) AND brad.person_id IN ((SELECT id FROM people WHERE name = 'Bradley Cooper'));


