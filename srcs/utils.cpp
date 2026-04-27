/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 23:23:29 by mivogel           #+#    #+#             */
/*   Updated: 2026/01/14 13:01:20 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.hpp"
#include <cctype>

// Supprime les espaces, tabulations et retours à la ligne au début et à la fin d'une chaîne
std::string trim(const std::string &str)
{
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == std::string::npos)
        return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

// Convertit une chaîne en majuscules
std::string toUpperCase(const std::string &str)
{
    std::string result = str;
    for (size_t i = 0; i < result.length(); ++i)
        result[i] = std::toupper(static_cast<unsigned char>(result[i]));
    return result;
}

// Nettoie et tronque le username selon les standards IRC
// Garde uniquement les caractères alphanumériques, -, _, .
// Tronque à maxLen caractères
// Préfixe avec ~ si modifications nécessaires (simule Ident échoué)
std::string sanitizeUsername(const std::string &username, size_t maxLen)
{
    std::string result;
    bool modified = false;
    
    for (size_t i = 0; i < username.length() && result.length() < maxLen; ++i)
    {
        char c = username[i];
        // Garder uniquement alphanumériques, -, _, .
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.')
        {
            result += c;
        }
        else
        {
            modified = true; // Caractère invalide ignoré
        }
    }
    
    // Si tronqué ou modifié, préfixer avec ~
    if (modified || username.length() > maxLen)
    {
        if (result.length() >= maxLen)
            result = result.substr(0, maxLen - 1);
        result = "~" + result;
    }
    
    return result;
}

// Valide un nickname selon les règles IRC (longueur max 9, caractères autorisés)
bool isValidNickname(const std::string &nick)
{
    if (nick.empty() || nick.length() > 30)
        return false;
    
    char first = nick[0];
    if (!std::isalpha(first) && first != '[' && first != ']' && first != '\\' && 
        first != '`' && first != '^' && first != '{' && first != '}' && first != '|' && first != '_')
        return false;
    
    for (size_t i = 1; i < nick.length(); ++i)
    {
        char c = nick[i];
        if (!std::isalnum(c) && c != '-' && c != '[' && c != ']' && c != '\\' && 
            c != '`' && c != '^' && c != '{' && c != '}' && c != '|' && c != '_')
            return false;
    }
    
    return true;
}

// Valide un nom de channel selon les règles IRC (commence par # ou &, pas d'espaces, max 50 chars)
bool isValidChannelName(const std::string &name)
{
    if (name.empty() || name.length() > 50)
        return false;
    char first = name[0];
    if (first != '#' && first != '&')
        return false;
    for (size_t i = 1; i < name.length(); ++i)
    {
        char c = name[i];
        if (std::isspace(c) || c == 7) // espace ou caractère bell
            return false;
    }
    return true;
}

// Découpe une chaîne de caractères en un vecteur de mots selon un délimiteur
std::vector<std::string> splitCommand(const std::string &str, char delimiter)
{
    std::vector<std::string> res;
    std::stringstream ss(str);
    std::string buffer;

    while (std::getline(ss, buffer, delimiter))
    {
		if(!buffer.empty())
			res.push_back(buffer);
    }

    return res;
}

void parseArgOnCommas(std::vector<std::string>& result, const std::string &arg)
{
    size_t pos = arg.find(',');
    if (pos == std::string::npos)
    {
        result.push_back(arg);
        return;
    }
    result.push_back(arg.substr(0, pos));
    parseArgOnCommas(result, arg.substr(pos + 1));
}
