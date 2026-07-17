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
 // -=- Registry.h

 // C++ wrappers around the Win32 Registry APIs

#ifndef __RFB_WIN32_INI_FILE_H__
#define __RFB_WIN32_INI_FILE_H__

#include <string>

#include <windows.h>
#include <rfb_win32/Security.h>
#include <rfb_win32/SettingsKey.h>

namespace rfb {

    namespace win32 {

        class Ini : public SettingsKey
        {
        public:
            // No key open
            Ini();

            // Calls close() internally
            virtual ~Ini();

        public:
            // Set the (discretionary) access control list for the key
            void setDACL(const PACL acl, bool inheritFromParent = true) override;

            // Delete a subkey/value
            void deleteKey(const char* name) const override;
            void deleteValue(const char* name) const override;


            // Block waiting for a registry change, OR return immediately and notify the
            // event when there is a change, if specified
            void awaitChange(bool watchSubTree, DWORD filter, HANDLE event = nullptr) const override;

            void setExpandString(const char* valname, const char* s) const override;
            void setString(const char* valname, const char* s) const override;
            void setBinary(const char* valname, const void* data, size_t length) const override;
            void setInt(const char* valname, int i) const override;
            void setBool(const char* valname, bool b) const override;

            std::string getString(const char* valname) const override;
            std::string getString(const char* valname, const char* def) const override;

            std::vector<uint8_t> getBinary(const char* valname) const override;
            std::vector<uint8_t> getBinary(const char* valname, const uint8_t* def, size_t deflength) const override;

            int getInt(const char* valname) const override;
            int getInt(const char* valname, int def) const override;

            bool getBool(const char* valname) const override;
            bool getBool(const char* valname, bool def) const override;

            std::string getRepresentation(const char* valname) const override;

            bool isValue(const char* valname) const override;
            const char* getValueName(int i) override;

        protected:
            std::string _strFile;
            std::string _strName;
        };

    };

};

#endif // __RFB_WIN32_REG_CONFIG_H__
