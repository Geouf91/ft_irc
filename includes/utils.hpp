/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mivogel <mivogel@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 23:23:01 by mivogel           #+#    #+#             */
/*   Updated: 2026/01/13 16:24:10 by mivogel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include <string>
#include <vector>
#include <sstream>

std::string					trim(const std::string &str);
std::string					toUpperCase(const std::string &str);
std::string					sanitizeUsername(const std::string &username, size_t maxLen = 10);
bool						isValidNickname(const std::string &nick);
bool						isValidChannelName(const std::string &name);
std::vector<std::string>	splitCommand(const std::string &str, char delimiter);
void						parseArgOnCommas(std::vector<std::string>& result, const std::string &arg);