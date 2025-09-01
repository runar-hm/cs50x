SELECT name FROM people, directors, ratings, movies
WHERE directors.person_id = people.id
AND directors.movie_id = movies.id
AND ratings.movie_id = movies.id
AND ratings.rating >= 9.0;
