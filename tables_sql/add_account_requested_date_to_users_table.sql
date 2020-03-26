
ALTER TABLE users ADD COLUMN account_request_date DATE DEFAULT NULL;

UPDATE users u, history h 
  SET u.account_request_date=h.changeDate 
  WHERE 
    h.tbl='users'  AND 
    h.col='UserID' AND
    h.old IS NULL  AND
    u.UserID=h.new;
