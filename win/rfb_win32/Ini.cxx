/*
  Modified by Ivan Jachny (SNC) on 2026-07-17
*/
/* Copyright (C) 2002-2005 RealVNC Ltd.  All Rights Reserved.
 *
 * This is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this software; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307,
 * USA.
 */

 // -=- Registry.cxx

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <core/LogWriter.h>
#include <core/string.h>

#include <rfb_win32/Ini.h>
#include <rfb_win32/Security.h>

#include <rdr/MemOutStream.h>
#include <rdr/HexOutStream.h>
#include <rdr/HexInStream.h>

#include <stdlib.h>

using namespace core;
using namespace rfb;
using namespace rfb::win32;


static LogWriter vlog("IniFile");


Ini::Ini()
{
    CHAR szBuffer[MAX_PATH] = { 0 };
    GetModuleFileName(NULL, szBuffer, MAX_PATH);

    if (strlen(szBuffer) > 0)
    {
        int nPos = (int)strlen(szBuffer) - 1;
        while (nPos >= 0)
        {
            if (szBuffer[nPos] == '\\')
            {
                szBuffer[nPos] = 0;
                break;
            }
            nPos--;
        }

        _strFile = szBuffer;
    }

    _strFile += "\\sncvnc.snc";
}

Ini::~Ini() 
{
}

void Ini::setDACL(const PACL, bool) 
{
}

void Ini::deleteKey(const char*) const 
{
}

void Ini::deleteValue(const char*) const 
{
}

void Ini::awaitChange(bool, DWORD, HANDLE) const 
{
}

void Ini::setExpandString(const char* valname, const char* value) const 
{
    setString(valname, value);
}

void Ini::setString(const char* valname, const char* value) const 
{
    WritePrivateProfileString("Main", valname, value, _strFile.c_str());
}

void Ini::setBinary(const char* valname, const void* value, size_t len) const
{
    std::string strValue = binToHex((const uint8_t*)value, len);
    setString(valname, strValue.c_str());
}

void Ini::setInt(const char* valname, int value) const 
{
    std::string strValue = std::to_string(value);
    WritePrivateProfileString("Main", valname, strValue.c_str(), _strFile.c_str());
}

void Ini::setBool(const char* valname, bool value) const
{
    setInt(valname, value ? 1 : 0);
}

std::string Ini::getString(const char* valname) const 
{
    return getRepresentation(valname);
}

std::string Ini::getString(const char* valname, const char* def) const 
{
    try {
        return getString(valname);
    }
    catch (std::exception&) {
        return def;
    }
}

std::vector<uint8_t> Ini::getBinary(const char* valname) const 
{
    std::string hex = getRepresentation(valname);
    return hexToBin(hex.data(), hex.size());
}
std::vector<uint8_t> Ini::getBinary(const char* valname, const uint8_t* def, size_t deflen) const 
{
    try {
        return getBinary(valname);
    }
    catch (std::exception&) {
        std::vector<uint8_t> out(deflen);
        memcpy(out.data(), def, deflen);
        return out;
    }
}

int Ini::getInt(const char* valname) const 
{
    return atoi(getRepresentation(valname).c_str());
}

int Ini::getInt(const char* valname, int def) const 
{
    try {
        return getInt(valname);
    }
    catch (std::exception&) {
        return def;
    }
}

bool Ini::getBool(const char* valname) const 
{
    return getInt(valname) > 0;
}
bool Ini::getBool(const char* valname, bool def) const 
{
    return getInt(valname, def ? 1 : 0) > 0;
}

std::string Ini::getRepresentation(const char* valname) const 
{
    char pData[255] = { 0 };
    GetPrivateProfileString("Main", valname, "", pData, sizeof(pData) - 1, _strFile.c_str());
    return pData;
}

bool Ini::isValue(const char* valname) const 
{
    try {
        getRepresentation(valname);
        return true;
    }
    catch (std::exception&) {
        return false;
    }
}

const char* Ini::getValueName(int i)
{
    CHAR szParamsBuffer[65535] = { 0 };
    CHAR* szParam = szParamsBuffer;
    GetPrivateProfileSection("Main", szParamsBuffer, 65535, _strFile.c_str());

    _strName = "";
    int nIndex = 0;
    while (szParam[0])
    {
        if (i != nIndex++)
        {
            szParam = szParam + strlen(szParam) + 1;
            continue;
        }

        _strName = szParam;
        INT nPos = _strName.find('=');
        if (nPos == -1) return nullptr;

        _strName = _strName.substr(0, nPos);
        return _strName.c_str();
    }

    return nullptr;
}
