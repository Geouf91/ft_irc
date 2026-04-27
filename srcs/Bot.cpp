#include "Bot.hpp"

static volatile sig_atomic_t g_running = 1;

int main(int argc, char **argv)
{
    if (argc != 4)
    {
        std::cerr << "Usage: " << argv[0] << " <host> <port> <password>" << std::endl;
        return 1;
    }
    
    std::string host = argv[1];
    if (host == "localhost")
        host = "127.0.0.1";
    int port = atoi(argv[2]);
    std::string password = argv[3];
    
    Bot bot(host, port, password);
    bot.start();
    
    return 0;
}

/******************************************************/
/*              Bot Implementation                    */
/******************************************************/

Bot::Bot(const std::string &host, int port, const std::string &password)
    : _socket(-1), _nickname("IRCBot"), _serverHost(host), _serverPort(port), _password(password)
{
    _commands["!help"] = &Bot::help;
    _commands["!slot"] = &Bot::slotMachine;
    _commands["!flip"] = &Bot::flip;
    _commands["!roll"] = &Bot::roll;
}

Bot::~Bot()
{
    if (_socket != -1)
    {
        close(_socket);
    }
}

/******************************************************/
/*              Signal Handling                       */
/******************************************************/

static void signalHandler(int signum)
{
    (void)signum;
    g_running = 0;
}

static void setupSignalHandlers()
{
    struct sigaction sa;
    sa.sa_handler = signalHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
}

/******************************************************/
/*              Server connection                     */
/******************************************************/

bool Bot::start()
{
    srand(static_cast<unsigned int>(::time(NULL)));
    
    // Ignore SIGPIPE to handle broken pipe gracefully
    signal(SIGPIPE, SIG_IGN);
    
    if (!connectToServer())
        return false;
    
    registerToServer();
    setupSignalHandlers();
    
    run();
    return true;
}

bool Bot::connectToServer()
{
    _socket = socket(AF_INET, SOCK_STREAM, 0);
    if (_socket == -1)
    {
        std::cerr << "Failed to create socket" << std::endl;
        return false;
    }
    
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(_serverPort);
    
    if (inet_pton(AF_INET, _serverHost.c_str(), &serverAddr.sin_addr) <= 0)
    {
        std::cerr << "Invalid address" << std::endl;
        return false;
    }
    
    if (connect(_socket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0)
    {
        std::cerr << "Connection failed" << std::endl;
        return false;
    }
    
    std::cout << "Connected to server " << _serverHost << ":" << _serverPort << std::endl;
    return true;
}

void Bot::registerToServer()
{
    sendMessage("PASS " + _password + "\r\n");
    if (!g_running) return;
    sendMessage("NICK " + _nickname + "\r\n");
    if (!g_running) return;
    sendMessage("USER ircbot 0 * :IRC Bot\r\n");
}

void Bot::run()
{
    struct pollfd fds[1];
    fds[0].fd = _socket;
    fds[0].events = POLLIN;
    
    char buffer[1024];
    
    while (g_running)
    {
        int pollResult = poll(fds, 1, 1000);
        
        if (pollResult < 0)
        {
            std::cerr << "Poll error" << std::endl;
            break;
        }
        
        if (pollResult == 0)
            continue;
        
        if (fds[0].revents & POLLIN)
        {
            int bytesRead = recv(_socket, buffer, sizeof(buffer) - 1, 0);
            
            if (bytesRead <= 0)
            {
                if (bytesRead == 0)
                    std::cout << "Server closed connection" << std::endl;
                else
                    std::cerr << "Connection error" << std::endl;
                break;
            }
            
            buffer[bytesRead] = '\0';
            _buffer += buffer;
            
            size_t pos;
            while ((pos = _buffer.find("\r\n")) != std::string::npos)
            {
                std::string message = _buffer.substr(0, pos);
                _buffer.erase(0, pos + 2);
                
                if (!message.empty())
                {
                    processMessage(message);
                }
            }
        }
    }
    
    // Cleanup
    std::cout << "Bot shutting down..." << std::endl;
    if (_socket != -1)
    {
        close(_socket);
        _socket = -1;
    }
}

/******************************************************/
/*              Message Handling                      */
/******************************************************/

void Bot::sendMessage(const std::string &message)
{
    ssize_t result = send(_socket, message.c_str(), message.length(), MSG_NOSIGNAL);
    if (result < 0)
    {
        std::cerr << "Failed to send message" << std::endl;
        g_running = 0;
        return;
    }
    std::cout << ">> " << message;
}

void Bot::extractSender(const std::string &message, std::string &sender)
{
    size_t endPos = message.find(' ');
    sender = message.substr(1, endPos - 1);
    sender = sender.substr(0, sender.find('!'));
}

void Bot::extractCommandArgs(const std::string &message, std::string &command, std::string &args)
{
    size_t firstSpace = message.find(' ');
    size_t secondSpace = message.find(' ', firstSpace + 1);
    
    if (firstSpace != std::string::npos)
    {
        command = message.substr(firstSpace + 1, secondSpace - firstSpace - 1);
        
        if (secondSpace != std::string::npos)
        {
            args = message.substr(secondSpace + 1);
        }
    }
}
void Bot::processMessage(const std::string &message)
{
    std::cout << "<< " << message << std::endl;
    
    // Handle ERROR messages (connection closing)
    if (message.find("ERROR") == 0)
    {
        std::cerr << "Server error: " << message << std::endl;
        g_running = 0;
        return;
    }
    
    // Handle numeric replies
    if (message[0] == ':')
    {
        size_t firstSpace = message.find(' ');
        if (firstSpace != std::string::npos)
        {
            size_t secondSpace = message.find(' ', firstSpace + 1);
            if (secondSpace != std::string::npos)
            {
                std::string numeric = message.substr(firstSpace + 1, secondSpace - firstSpace - 1);
                // 464 ERR_PASSWDMISMATCH
                if (numeric == "464")
                {
                    std::cerr << "Password mismatch - disconnecting" << std::endl;
                    g_running = 0;
                    return;
                }
            }
        }
    }
    
    if (message[0] != ':')
        return;
    
    std::string sender, command, args;

    extractSender(message, sender);
    extractCommandArgs(message, command, args);

    // std::cout << "Parsed - Sender: " << sender << ", Command: " << command << ", Args: " << args << std::endl;

    // Parse IRC message format: :prefix COMMAND params :trailing
    // ":" + client->getNickname() + "!" + client->getUsername() + "@localhost PRIVMSG " + target + " :" + message + "\r\n";
    if (command == "PRIVMSG")
    {        
        handlePrivmsg(sender, args);
    }
    // ":" + client->getNickname() + "!" + client->getUsername() + "@localhost INVITE " + targetClient->getNickname() + " " + channel->getName() + "\r\n";
    else if (command == "INVITE")
    {
        handleInvite(sender, args);
    }
    else if (command == "JOIN")
    {
        handleJoin(sender, args);
    }
    else if (command == "PING")
    {
        sendMessage("PONG" + args + "\r\n");
    }
}

/******************************************************/
/*              Command Handlers                      */
/******************************************************/

void Bot::handleJoin(const std::string &sender, const std::string &channel)
{
    if (sender == _nickname)
        return;
    sendMessage("PRIVMSG " + channel + " :Welcome " + sender + " to the channel " + channel + "! I'm IRCBot. Type !help for commands.\r\n");
}

void Bot::handlePrivmsg(const std::string &sender, const std::string &args)
{
    size_t targetEnd = args.find(' ');
    std::string target = args.substr(0, targetEnd);
    
    size_t textStart = args.find(':', targetEnd);
    std::string text = args.substr(textStart + 1);

    // Check if message starts with !command
    if (text.empty())
        return;

    if (text[0] != '!' && sender != _nickname)
    {
        if (target[0] != '#')
            target = sender;
        if (text.find("hello") != std::string::npos || text.find("Hello") != std::string::npos
            || text.find("hi") != std::string::npos || text.find("Hi") != std::string::npos)
        {
            sendMessage("PRIVMSG " + target + " :Hello " + sender + "! 👋\r\n");
        }
        if (text.find("ping") != std::string::npos || text.find("Ping") != std::string::npos)
        {
            sendMessage("PRIVMSG " + target + " :Pong! 🏓\r\n");
        }
        if (text.find("Marco") != std::string::npos)
        {
            sendMessage("PRIVMSG " + target + " :Polo! 🏖️\r\n");
        }
        return;
    }
    
    if (target[0] != '#')
        target = sender;
    
    std::cout << "Bot command received: " << text << " from " << sender << std::endl;
    
    std::map<std::string, void (Bot::*)(const std::string &, const std::string &)>::const_iterator it = _commands.find(text);
    if (it != _commands.end())
    {
        (this->*(it->second))(target, sender);
    }
}

void Bot::handleInvite(const std::string &sender, const std::string &args)
{
	std::string channel;
	size_t spacePos = args.find(' ');
    if (spacePos != std::string::npos)
        channel = args.substr(spacePos + 1);
    std::cout << "Invited to " << channel << " by " << sender << std::endl;
    sendMessage("JOIN " + channel + "\r\n");
    sendMessage("PRIVMSG " + channel + " :Hello! I'm IRCBot. Type !help for commands.\r\n");
}


/******************************************************/
/*              Bot Commands                          */
/******************************************************/
void Bot::help(const std::string &channel, const std::string &/*requester*/)
{
    sendMessage("PRIVMSG " + channel + " :Available commands:\r\n");
    sendMessage("PRIVMSG " + channel + " :!help - Show this help message\r\n");
    sendMessage("PRIVMSG " + channel + " :!slot - Play slot machine\r\n");
	sendMessage("PRIVMSG " + channel + " :!flip - Flip a coin\r\n");
	sendMessage("PRIVMSG " + channel + " :!roll - Roll a dice\r\n");
}

void Bot::slotMachine(const std::string &channel, const std::string &sender)
{
	static const std::string symbols[] = {"🍒", "🍋", "🍊", "🍇", "🍉", "💎", "⭐", "🔔"};
	std::string reel1 = symbols[rand() % 8];
	std::string reel2 = symbols[rand() % 8];
	std::string reel3 = symbols[rand() % 8];
	
	std::string line1 = "🎰 " + sender + " has triggered the slot machine 🎰!";
	std::string line2 = "╔══════════════╗";
	std::string line3 = "║ " + reel1 + " │ " + reel2 + " │ " + reel3 + " ║";
	std::string line4 = "╚══════════════╝";
	std::string line5;

	// other option to show result in one line:
	// std::string message = "🎰 [" + reel1 + reel2 + reel3 + "] " + result;
	// 🎰 [🍒🍋🍊] Better luck next time!
	
	if (reel1 == reel2 && reel2 == reel3)
		line5 = "🎰 🎉 " + sender + " wins the jackpot! 🎉 🎰";
	else
		line5 = "🎰 Better luck next time, " + sender + "! 🎰";
	
	sendMessage("PRIVMSG " + channel + " :" + line1 + "\r\n");
	sendMessage("PRIVMSG " + channel + " :" + line2 + "\r\n");
	sendMessage("PRIVMSG " + channel + " :" + line3 + "\r\n");
	sendMessage("PRIVMSG " + channel + " :" + line4 + "\r\n");
	sendMessage("PRIVMSG " + channel + " :" + line5 + "\r\n");
}

// !flip - Flip a coin
void Bot::flip(const std::string &channel, const std::string &sender)
{
    (void)sender;
    const char* result = (rand() % 2 == 0) ? "🪙 Heads! 🪙" : "🪙 Tails! 🪙";
    sendMessage("PRIVMSG " + channel + " :" + result + "\r\n");
}

// !roll - Roll a dice
void Bot::roll(const std::string &channel, const std::string &sender)
{
    (void)sender;
    int result = (rand() % 6) + 1;
    std::stringstream ss;
    ss << result;
    std::string resultStr = ss.str();
    sendMessage("PRIVMSG " + channel + " :🎲 You rolled a " + resultStr + " 🎲\r\n");
}
