/*
 *  gucefMULTIPLAY: GUCEF module providing multiplayer RAD functionality
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_MULTIPLAY_CLOBBYSETTINGSSCHEMA_H
#define GUCEF_MULTIPLAY_CLOBBYSETTINGSSCHEMA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_MULTIPLAY_MACROS_H
#include "gucefMULTIPLAY_macros.h"
#define GUCEF_MULTIPLAY_MACROS_H
#endif /* GUCEF_MULTIPLAY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MULTIPLAY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One game setting of a lobby: what it is, what values it takes and who may change it
 */
class GUCEF_MULTIPLAY_EXPORT_CPP CLobbySettingDef
{
    public:

    /**
     *  uiHint of a setting that is not for the eyes of a player, such as a version or data of the game in text: it is a setting like
     *  any other, kept, checked and sent, and a form leaves it out
     */
    static const char* const HiddenUiHint;      /**< "hidden" */

    enum EType
    {
        TYPE_BOOL   = 0 ,
        TYPE_INT    = 1 ,
        TYPE_FLOAT  = 2 ,
        TYPE_ENUM   = 3 ,
        TYPE_STRING = 4 ,
        TYPE_DURATION = 5            /**< a length of time, stored as a whole number of minutes: it is checked like TYPE_INT and shown as hours and minutes */
    };
    typedef enum EType TType;

    enum EChangePolicy
    {
        CHANGEPOLICY_BOSS  = 0 ,     /**< only the boss changes it */
        CHANGEPOLICY_VOTE  = 1 ,     /**< the boss changes it, a proposal of anyone else becomes a vote */
        CHANGEPOLICY_ANY   = 2 ,     /**< every member changes it */
        CHANGEPOLICY_OWNER = 3       /**< it belongs to a member: only that member changes it */
    };
    typedef enum EChangePolicy TChangePolicy;

    CORE::CString m_key;
    CORE::CString m_label;
    TType m_type;
    CORE::CString m_defaultValue;
    Float64 m_minValue;
    Float64 m_maxValue;
    Float64 m_step;                               /**< 0 for any value between min and max */
    bool m_hasRange;
    CORE::CString::StringVector m_options;        /**< the values of an ENUM */
    TChangePolicy m_changePolicy;
    CORE::CString m_uiHint;
    CORE::CString m_group;
    CORE::CString m_unit;                         /**< what the value counts, shown after it: "s", "%" ... empty for none */
    CORE::CString m_enabledByKey;                 /**< the key of the setting that has to have enabledByValue for this one to be editable; empty for always editable */
    CORE::CString m_enabledByValue;

    CLobbySettingDef( void );

    /** Checks a value against the type, range, step and options */
    bool IsValidValue( const CORE::CString& value, CORE::CString& reason ) const;

    /** Whether two values of this setting are the same value: "true" and "1" are for a yes or no, "4" and "4.0" for a number */
    bool IsSameValue( const CORE::CString& a, const CORE::CString& b ) const;

    /** Whether a form leaves the setting out, see HiddenUiHint */
    bool IsHidden( void ) const;

    /** Whether the setting depends on the value of another setting */
    bool HasEnabledBy( void ) const;

    /** Whether the setting is editable given the current value of the setting it depends on, true when it depends on none.
     *  Only editability depends on it: the value of the setting stays valid, kept and sent to the game when it is not editable. */
    bool IsEnabledByValue( const CLobbySettingDef& controller, const CORE::CString& controllerValue ) const;

    void Save( CORE::CDataNode& node ) const;

    void Load( const CORE::CDataNode& node );

    static const char* TypeToString( TType type );
    static TType StringToType( const CORE::CString& type );
    static const char* ChangePolicyToString( TChangePolicy policy );
    static TChangePolicy StringToChangePolicy( const CORE::CString& policy );
};

/*-------------------------------------------------------------------------*/

/**
 *  The settings a game offers in its lobbies. The game gives it, it travels with the lobby so any client can
 *  show the settings without knowing the game.
 */
class GUCEF_MULTIPLAY_EXPORT_CPP CLobbySettingsSchema : public CORE::CIConfigurable
{
    public:

    /**
     *  The keys of the settings that name the map and the mode of the game. The listing of a lobby shows their m_values;
     *  a game whose settings have other keys has no map or mode in the list
     */
    static const char* const MapSettingKey;     /**< "map" */
    static const char* const ModeSettingKey;    /**< "mode" */

    typedef GUCEF::vector< CLobbySettingDef > TSettingDefVector;

    TSettingDefVector m_settings;
    CORE::CString::StringVector m_factions;       /**< what a slot can pick, empty for anything */
    CORE::CString::StringVector m_colours;        /**< what a slot can pick, empty for anything */
    bool m_uniqueColours;                         /**< no two slots with the same colour */

    CLobbySettingsSchema( void );

    CLobbySettingsSchema( const CLobbySettingsSchema& src );

    virtual ~CLobbySettingsSchema();

    CLobbySettingsSchema& operator=( const CLobbySettingsSchema& src );

    const CLobbySettingDef* FindSetting( const CORE::CString& key ) const;

    void AddSetting( const CLobbySettingDef& def );

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MULTIPLAY_CLOBBYSETTINGSSCHEMA_H ? */
