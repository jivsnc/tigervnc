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
 // -=- SettingsKey.h

 // C++ wrappers around the Win32 SettingsKey APIs

#ifndef __RFB_WIN32_SETTINGS_KEY_H__
#define __RFB_WIN32_SETTINGS_KEY_H__

#include <string>

#include <windows.h>
#include <rfb_win32/Security.h>

namespace rfb {

    namespace win32 {

        class SettingsKey
        {
        public:
            HKEY key;

        private:
            bool freeKey;

        private:
            // Closes current key, if required
            void close()
            {
                if (freeKey) 
                {
                    RegCloseKey(key);
                    key = nullptr;
                }
            }

        public:
            // No key open
            SettingsKey() : key(nullptr), freeKey(false)
            {
            }

            // Duplicate the specified existing key
            SettingsKey(const HKEY k) : key(nullptr), freeKey(false)
            {
                LONG result = RegOpenKeyEx(k, nullptr, 0, KEY_ALL_ACCESS, &key);
                if (result != ERROR_SUCCESS) throw core::win32_error("RegOpenKeyEx(HKEY)", result);
                freeKey = true;
            }

            /*SettingsKey(const SettingsKey& k) : key(nullptr), freeKey(false)
            {
                LONG result = RegOpenKeyEx(k.key, nullptr, 0, KEY_ALL_ACCESS, &key);
                if (result != ERROR_SUCCESS) throw core::win32_error("RegOpenKeyEx(SettingsKey&)", result);
                freeKey = true;
            }*/

            // Calls close() internally
            virtual ~SettingsKey() 
            {
                close();
            }

            void setHKEY(HKEY k, bool fK)
            {
                close();
                freeKey = fK;
                key = k;
            }

            // Returns true if key was created, false if already existed
            bool createKey(const SettingsKey& root, const char* name)
            {
                close();
                LONG result = RegCreateKey(root.key, name, &key);
                if (result != ERROR_SUCCESS) throw core::win32_error("RegCreateKeyEx", result);
                freeKey = true;
                return true;
            }

            // Opens key if it exists, or raises an exception if not
            void openKey(const SettingsKey& root, const char* name, bool readOnly = false)
            {
                close();
                LONG result = RegOpenKeyEx(root.key, name, 0, readOnly ? KEY_READ : KEY_ALL_ACCESS, &key);
                if (result != ERROR_SUCCESS) throw core::win32_error("RegOpenKeyEx (open)", result);
                freeKey = true;
            }

            // Set the (discretionary) access control list for the key
            virtual void setDACL(const PACL, bool) { }

            // Delete a subkey/value
            virtual void deleteKey(const char*) const { }
            virtual void deleteValue(const char*) const { }


            // Block waiting for a registry change, OR return immediately and notify the
            // event when there is a change, if specified
            virtual void awaitChange(bool, DWORD, HANDLE) const {}

            virtual void setExpandString(const char*, const char*) const {}
            virtual void setString(const char*, const char*) const {}
            virtual void setBinary(const char*, const void*, size_t) const {}
            virtual void setInt(const char*, int) const {}
            virtual void setBool(const char*, bool) const {}

            virtual std::string getString(const char*) const { return ""; }
            virtual std::string getString(const char*, const char*) const { return ""; }

            virtual std::vector<uint8_t> getBinary(const char*) const { return std::vector<uint8_t>(); }
            virtual std::vector<uint8_t> getBinary(const char*, const uint8_t*, size_t) const { return std::vector<uint8_t>(); }

            virtual int getInt(const char*) const { return 0; }
            virtual int getInt(const char*, int) const { return 0; }

            virtual bool getBool(const char*) const { return false; }
            virtual bool getBool(const char*, bool) const { return false; }

            virtual std::string getRepresentation(const char*) const { return ""; }

            virtual bool isValue(const char*) const { return false; }

            // Get the name of value/key number "i"
            // If there are fewer than "i" values then return 0
            // NAME IS OWNED BY RegKey OBJECT!
            virtual const char* getValueName(int) { return nullptr; }
        };
    };

};

#endif // __RFB_WIN32_REG_CONFIG_H__
