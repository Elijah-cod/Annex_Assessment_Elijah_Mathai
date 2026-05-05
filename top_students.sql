-- Get the top 3 students by score.
-- If two students have the same score, the smaller ID comes first.
SELECT
    ID,
    NAME
FROM STUDENT
ORDER BY SCORE DESC, ID ASC
LIMIT 3;
