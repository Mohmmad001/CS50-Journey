SELECT name FROM people JOIN ratings ON  (rating >=9) JOIN directors ON directors.movie_id = ratings.movie_id WHERE directors.person_id = people.id;
