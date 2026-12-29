## Obtaining your API credentials

To build Exteraless Desktop you need to provide your own **api_id** and **api_hash** for Telegram API access.

How to obtain **api_id** and **api_hash** is described here: [https://core.telegram.org/api/obtaining_api_id](https://core.telegram.org/api/obtaining_api_id).

If you are building the application only for testing and not for distribution, you can use TEST ONLY credentials. They are very limited by the Telegram API server:

**api_id**: 17349
**api_hash**: 344583e45741c457fe1862106095a5eb

Your users will start getting internal server errors on login if you deploy an app using those **api_id** and **api_hash**.
