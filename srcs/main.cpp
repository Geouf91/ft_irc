/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 11:19:52 by mivogel           #+#    #+#             */
/*   Updated: 2025/12/30 16:08:17 by salsoysa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"
#include "Server.hpp"
#include "utils.hpp"

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << " <port> <password>" << std::endl;
        return 1;
    }

    Server::setupSignals();

    try
    {
        Server server(argv[1], argv[2]);
        server.start();
    }
    catch(const std::exception& e)
    {
        std::cerr << RED "Error: " << e.what() << RESET << std::endl;
    }
    return 0;
}

// ./ircserver 6667 yourpassword
// nc localhost 6667
// PASS yourpassword
// NICK mynick
// USER myuser 0 * :My Real Name
//
// irssi
// /connect localhost <port> <pass_if_you_want>
// /quote PASS password --> if not already done with /connect ...
// /quote JOIN #chan
// /quote PRIVMSG #chan :... /// or /quote PRIVMSG <user> :...
