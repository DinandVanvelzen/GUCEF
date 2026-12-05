/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CINSTALLSETTINGS_H
#define GUCEF_GUI_CINSTALLSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_GUI_EAUTOUPDATEMODE_H
#include "gucefGUI_EAutoUpdateMode.h"
#define GUCEF_GUI_EAUTOUPDATEMODE_H
#endif /* GUCEF_GUI_EAUTOUPDATEMODE_H ? */

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How an application that downloads content (products, updates, assets) treats its downloads and installs: where the
 *  content goes, how much of the connection it may use, how many downloads run side by side, what it does by itself when an
 *  update is available, whether it may share what it has downloaded, and in which order it asks its sources.
 *
 *  The sources are known by name only: the application tells which sources it has (CInstallSettingsForm::SetAvailableSources())
 *  and what the names mean is its business, so this class and its page know nothing of where content comes from.
 *
 *  A limit of 0 is no limit. The class is plain values with accessors, a copy of it is what the page works on and what
 *  an application hands to the part that downloads.
 */
class GUCEF_GUI_PUBLIC_CPP CInstallSettings : public CORE::CIConfigurable
{
    public:

    typedef GUCEF::vector< CString > TStringVector;

    /** The name of the config section: SaveConfig() writes it in the node it gets, LoadConfig() reads it from there */
    static const CString ConfigSectionName;

    /** The least number of downloads that run side by side, and the number a new settings object has */
    enum EParallelDownloads
    {
        MIN_PARALLEL_DOWNLOADS      = 1 ,
        DEFAULT_PARALLEL_DOWNLOADS  = 3
    };

    CInstallSettings( void );

    CInstallSettings( const CInstallSettings& src );

    virtual ~CInstallSettings();

    CInstallSettings& operator=( const CInstallSettings& src );

    bool operator==( const CInstallSettings& other ) const;

    bool operator!=( const CInstallSettings& other ) const;

    /** The folder content is installed in, a path of the file system of the application; empty when the application picks one */
    void SetInstallLocation( const CString& location );

    const CString& GetInstallLocation( void ) const;

    /** The most the application downloads per second, in KiB; 0 for no limit */
    void SetDownloadLimitKiBPerSecond( UInt32 limit );

    UInt32 GetDownloadLimitKiBPerSecond( void ) const;

    /** The most the application uploads per second (seeding), in KiB; 0 for no limit */
    void SetUploadLimitKiBPerSecond( UInt32 limit );

    UInt32 GetUploadLimitKiBPerSecond( void ) const;

    /** How many downloads run side by side; at least MIN_PARALLEL_DOWNLOADS, a lower number is raised to it */
    void SetParallelDownloads( UInt32 count );

    UInt32 GetParallelDownloads( void ) const;

    void SetAutoUpdateMode( EAutoUpdateMode mode );

    EAutoUpdateMode GetAutoUpdateMode( void ) const;

    /** Whether the application may share what it downloaded with others while it runs */
    void SetAllowSeeding( bool allowSeeding );

    bool GetAllowSeeding( void ) const;

    /**
     *  The sources in the order they are asked, the first first. Empty names and names that are already in the list
     *  (the first one counts) are left out
     */
    void SetSourceOrder( const TStringVector& sourceNames );

    const TStringVector& GetSourceOrder( void ) const;

    /** Writes the settings as the section ConfigSectionName in 'tree' */
    virtual bool SaveConfig( GUCEF::CORE::CDataNode& tree ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Reads the section ConfigSectionName of 'treeroot', or 'treeroot' itself when it is that section; what it lacks stays as it is */
    virtual bool LoadConfig( const GUCEF::CORE::CDataNode& treeroot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CString m_installLocation;
    UInt32 m_downloadLimitKiBPerSecond;
    UInt32 m_uploadLimitKiBPerSecond;
    UInt32 m_parallelDownloads;
    EAutoUpdateMode m_autoUpdateMode;
    bool m_allowSeeding;
    TStringVector m_sourceOrder;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CINSTALLSETTINGS_H ? */
