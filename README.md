*This project has been created as part of the 42 curriculum by ejones*

# MINITALK

- ## 1. Description

	The project entails sending a message from the client to a server. The server must then print the message

	For the bonus the server must ping the client to say the entire message was received


- ## 2. Instructions

	- ### 2.1 Makefile commands

		make - to compile \
		make bonus - to compile bonuses \
		make clean - to remove object files \
		make fclean - uses clean, then removes libraries \
		make re - uses fclean, and recompiles th whole project \

	- ### 2.2 Execution
		Steps :
		1. To test Minitalk first Compile the project
		2. Then pen two terminals
		3. First run server ```./server```
		4. Then run client ```./client <server pid> <string>```

		You can send a message from the client the server, so long as the server is still running.

- ## Resources
	links :
	- [bit logic](https://www.geeksforgeeks.org/digital-logic/logic-gates/)
	- [README formatting syntax](https://docs.github.com/en/get-started/writing-on-github/getting-started-with-writing-and-formatting-on-github/basic-writing-and-formatting-syntax)

	ChatGPT was used to get the idea of using the handshake system for acknowledging when a sugnal was received.




