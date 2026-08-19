# Crime System Test Guide

`run_crime_system.bat` চালান। প্রতিটি menu number লিখে Enter চাপুন।

| Option | কী দিয়ে test করবেন |
| --- | --- |
| 1. Add Suspect | নতুন ID `111` ব্যবহার করুন। একই ID দুইবার দেবেন না। |
| 2. Search Suspect | ID `101` অথবা `107` দিন। |
| 3. Update Suspect | ID `107` দিন, তারপর নতুন নাম/বয়স/তথ্য দিন। |
| 4. Delete Suspect | ID `110` দিন। এটি test record, delete করা নিরাপদ। |
| 5. Display Suspects | শুধু `5` দিন। ১০টি suspect দেখাবে। |
| 6. Add Crime Case | নতুন Case ID `1011` ব্যবহার করুন। |
| 7. Search Crime Case | Case ID `1001` অথবা `1007` দিন। |
| 8. Delete Crime Case | Case ID `1010` দিন। এটি test record, delete করা নিরাপদ। |
| 9. Display Crime Cases | শুধু `9` দিন। ১০টি case দেখাবে। |
| 10. Add Relationship | প্রথম ID `103`, দ্বিতীয় ID `104` দিন। |
| 11. Show Relationships | ID `101` দিন। |
| 12. Display Graph | শুধু `12` দিন। |
| 13. BFS | শুরু ID `101` দিন। |
| 14. DFS | শুরু ID `101` দিন। |
| 15. Save All Data | শুধু `15` দিন। |
| 16. Reload All Data | শুধু `16` দিন। |
| 0. Exit | শুধু `0` দিন; exit-এর সময় data save হবে। |

যদি delete করার পর আবার test data দরকার হয়, program বন্ধ করে আবার চালান। সব data file খালি হলে program automatic default sample data আবার তৈরি করবে।
