/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H
#define GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_CGAMEPADMAPPING_H
#include "gucefINPUT_CGamepadMapping.h"
#define GUCEF_INPUT_CGAMEPADMAPPING_H
#endif /* GUCEF_INPUT_CGAMEPADMAPPING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Mappings of device models to the standard gamepad layout, keyed by the GUID the community game controller database
 *  uses (built from bus, vendor, product and version). Text is read with our own parser of that format.
 *
 *  A line added later replaces a line with the same GUID, so sources are added from the most general to the most
 *  specific: the community database, then the file of the application, then the mappings of the player.
 *  Lines for another platform are skipped; lines without a platform are kept.
 */
class GUCEF_INPUT_PUBLIC_CPP CGamepadMappingDatabase
{
    public:

    CGamepadMappingDatabase( void );

    /** The platform name of the text format for the platform this is built for ("Linux", "Windows", "Mac OS X", ...) */
    static const char* GetCurrentPlatformName( void );

    /** Lines naming another platform are skipped; an empty filter keeps all lines */
    void SetPlatformFilter( const CString& platformName );
    const CString& GetPlatformFilter( void ) const;

    /** Adds one line; false for an invalid line (logged unless quiet) */
    bool AddMappingLine( const CString& line, bool quiet = false );

    bool AddMapping( const CGamepadMapping& mapping );

    /**
     *  Adds every line of a text (comments start with '#'). Returns the number of mappings added; invalid lines are
     *  counted in rejectedLineCount and logged once in total.
     */
    UInt32 AddMappingsFromText( const CString& text, UInt32* rejectedLineCount = GUCEF_NULL );

    /** Reads a mapping file from disk; an application that reads through its virtual file system passes the text */
    bool LoadFromFile( const CString& filePath, UInt32* addedCount = GUCEF_NULL );

    /**
     *  The mapping of a device: the GUID as it is, then with its CRC cleared, then with CRC and version cleared;
     *  NULL when none matches.
     */
    const CGamepadMapping* FindMapping( const CString& guid ) const;

    /** The first mapping with exactly this device name, for drivers that know no ids; NULL when none has it */
    const CGamepadMapping* FindMappingByName( const CString& name ) const;

    bool RemoveMapping( const CString& guid );

    UInt32 GetMappingCount( void ) const;

    void Clear( void );

    /**
     *  The GUID of a device as the text format builds it: bus, CRC of the name (0 here), vendor, product and version,
     *  each little endian 16 bit, with the driver signature and data in the last two bytes. Without vendor and product
     *  the name fills the bytes from the fourth on.
     */
    static CString BuildGuid( UInt16 bus, UInt16 vendorId, UInt16 productId, UInt16 version,
                              const CString& name = CString(), UInt8 driverSignature = 0, UInt8 driverData = 0 );

    /** The GUID with the CRC bytes zeroed */
    static CString ClearGuidCrc( const CString& guid );

    /** The GUID with the version bytes zeroed */
    static CString ClearGuidVersion( const CString& guid );

    /** Reads bus, vendor, product and version from a GUID; false for a GUID that is not 32 hexadecimal digits */
    static bool ParseGuid( const CString& guid, UInt16& bus, UInt16& vendorId, UInt16& productId, UInt16& version );

    private:

    typedef GUCEF::map< CString, CGamepadMapping > TMappingMap;

    TMappingMap m_mappings;
    CString m_platformFilter;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CGAMEPADMAPPINGDATABASE_H ? */
