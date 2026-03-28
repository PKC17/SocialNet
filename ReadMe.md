**How to Run**

Run PowerShell as administrator on windows/mac/Linux,

Make sure you are in the directory same as "main.cpp" and "runs.ps1".

Run the command **.\\runs.ps1 main.cpp**

NOTE: Make sure that running scripts is turned on for PowerShell on the device.



**Commands**

ADD\_USER <username> : This will add a new user. 

&#x09;NOTE : 1)There should be a single space between "ADD\_USER" and username. 

&#x09;       2)A new user with the same name will not be added.



ADD\_FRIEND <username1> <username2> : This will make users with names username1 and username2 friends.

&#x09;NOTE : 1)There should be a single space between ADD\_FRIEND and username1, and also between username1 and username2 in the input. 

&#x09;       2)If users with names username1 and username2 have already been added as friends, then they will not again be added as friends. 

&#x09;       3)If username1 and username2 are same then the command terminates, i.e. nothing is executed for this operation.

&#x20;



LIST\_FRIENDS <username> : This will list out all the friends of the user with name username alphabetically on the same line with spaces between them.

&#x09;NOTE : There should be a single space between "LIST\_FRIENDS" and username. 



SUGGEST\_FRIENDS <username> <N>	: This will suggest friends as required on the same line with spaces between them.

&#x09;NOTE : There should be a single space between "SUGGEST\_FRIENDS" and username, and also between username and N. 



DEGREES\_OF\_SEPARATION <username1> <username2> : This will output the minimum number of users(excluding username1 \& username2) that have to be

&#x09;				      passed through to reach from username1 to username2.

 	NOTE : 1)There should be a single space between DEGREES\_OF\_SEPARATION and username1, and between username1 and username2 in the input.

&#x09;       2)DEGREES\_OF\_SEPARATION is 0 for the same user.

&#x09;       3)DEGREES\_OF\_SEPARATION is -1 if it is not possible to reach username2 form username1.



ADD\_POST <username> "<post\_content>" : This will add a new post with content as "post\_content" (including the double quotes) in the given user's profile.

&#x09;NOTE : There should be a single space between "ADD\_POST" and username, and also between username and post\_content in the input.



OUTPUT\_POSTS <username> <N> : This will print the posts of that user as required on different lines.

 	NOTE : There should be a single space between "OUTPUT\_POSTS" and username, and also between username and N in the input.



END : to end the execution of code.



NOTE: 1) if any command is incorrectly written then "INCORRECT COMMAND ENTERED" will be printed. 

&#x20;     2) the names of users are treated as case-insensitive. All names are internally capitalized for any type of user name input.



**references:**

GeeksforGeeks

