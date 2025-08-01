# Write your MySQL query statement below
SELECT r.contest_id, 
ROUND(COUNT(DISTINCT r.user_id) * 100 / (SELECT COUNT(*) FROM Users), 2) AS percentage
FROM Register r
WHERE r.contest_id is NOT NULL
GROUP BY r.contest_id
ORDER BY percentage DESC, r.contest_id;
