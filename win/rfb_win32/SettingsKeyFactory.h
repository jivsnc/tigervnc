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

#ifndef __RFB_WIN32_SETTINGS_FACTORY_H__
#define __RFB_WIN32_SETTINGS_FACTORY_H__

#include <string>

#include <windows.h>
#include <rfb_win32/Registry.h>
#include <rfb_win32/Ini.h>

namespace rfb {

  namespace win32 {

    class SettingsKeyFactory
    {
    public:
        static SettingsKey* GetSetingsKey()
        {
            return new Ini();
        }
    };

    class SettingsKeyOwner
    {
    private:
        SettingsKey* _pSettings;

    public:
        SettingsKeyOwner()
        {
            _pSettings = SettingsKeyFactory::GetSetingsKey();
        }

        SettingsKeyOwner(SettingsKey* pSettings)
        {
            _pSettings = pSettings;
        }

        virtual ~SettingsKeyOwner()
        {
            if (_pSettings) delete _pSettings;
        }

        operator SettingsKey&()
        {
            return *_pSettings;
        }
        
        operator SettingsKey* ()
        {
            return _pSettings;
        }

        SettingsKey* operator->()
        {
            return _pSettings;
        }
    };
  };

};

#endif // __RFB_WIN32_REG_CONFIG_H__
