/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

#ifndef GUCEF_PROJECTGEN_TESTAPP_TESTZIPFIXTURE_H
#define GUCEF_PROJECTGEN_TESTAPP_TESTZIPFIXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>
#include <vector>

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace TESTFIXTURE {

/** A file of a fixture archive */
struct SFixtureFile
{
    std::string name;
    std::string data;
    bool isSymbolicLink;
};
typedef std::vector< SFixtureFile > TFixtureFileVector;

inline SFixtureFile
File( const std::string& name, const std::string& data )
{GUCEF_TRACE;

    SFixtureFile file;
    file.name = name;
    file.data = data;
    file.isSymbolicLink = false;
    return file;
}

inline SFixtureFile
Link( const std::string& name, const std::string& target )
{GUCEF_TRACE;

    SFixtureFile file = File( name, target );
    file.isSymbolicLink = true;
    return file;
}

/*-------------------------------------------------------------------------*/

inline void
PutLe16( std::string& out, unsigned long value )
{GUCEF_TRACE;

    out += (char) ( value & 0xFF );
    out += (char) ( ( value >> 8 ) & 0xFF );
}

inline void
PutLe32( std::string& out, unsigned long value )
{GUCEF_TRACE;

    PutLe16( out, value & 0xFFFF );
    PutLe16( out, ( value >> 16 ) & 0xFFFF );
}

inline unsigned long
Crc32( const std::string& data )
{GUCEF_TRACE;

    unsigned long crc = 0xFFFFFFFFUL;
    for ( size_t i=0; i<data.size(); ++i )
    {
        crc ^= (unsigned char) data[ i ];
        for ( int k=0; k<8; ++k )
            crc = ( crc >> 1 ) ^ ( 0xEDB88320UL & ( 0UL - ( crc & 1UL ) ) );
    }
    return ( ~crc ) & 0xFFFFFFFFUL;
}

/** Writes a zip file whose entries are stored, which is all a fixture needs */
inline bool
WriteZip( const CORE::CString& path, const TFixtureFileVector& files )
{GUCEF_TRACE;

    std::string body, directory;
    for ( size_t i=0; i<files.size(); ++i )
    {
        const SFixtureFile& file = files[ i ];
        const unsigned long crc = Crc32( file.data );
        const unsigned long offset = (unsigned long) body.size();

        PutLe32( body, 0x04034b50UL ); PutLe16( body, 20 ); PutLe16( body, 0 ); PutLe16( body, 0 );
        PutLe16( body, 0 ); PutLe16( body, 0x21 ); PutLe32( body, crc );
        PutLe32( body, (unsigned long) file.data.size() ); PutLe32( body, (unsigned long) file.data.size() );
        PutLe16( body, (unsigned long) file.name.size() ); PutLe16( body, 0 );
        body += file.name; body += file.data;

        PutLe32( directory, 0x02014b50UL ); PutLe16( directory, ( 3 << 8 ) | 20 ); PutLe16( directory, 20 ); PutLe16( directory, 0 );
        PutLe16( directory, 0 ); PutLe16( directory, 0 ); PutLe16( directory, 0x21 ); PutLe32( directory, crc );
        PutLe32( directory, (unsigned long) file.data.size() ); PutLe32( directory, (unsigned long) file.data.size() );
        PutLe16( directory, (unsigned long) file.name.size() ); PutLe16( directory, 0 ); PutLe16( directory, 0 );
        PutLe16( directory, 0 ); PutLe16( directory, 0 );
        PutLe32( directory, ( file.isSymbolicLink ? 0120777UL : 0100644UL ) << 16 );
        PutLe32( directory, offset );
        directory += file.name;
    }
    std::string zip = body + directory;
    PutLe32( zip, 0x06054b50UL ); PutLe16( zip, 0 ); PutLe16( zip, 0 );
    PutLe16( zip, (unsigned long) files.size() ); PutLe16( zip, (unsigned long) files.size() );
    PutLe32( zip, (unsigned long) directory.size() ); PutLe32( zip, (unsigned long) body.size() ); PutLe16( zip, 0 );

    if ( !CORE::CreateDirs( CORE::StripFilename( path ) ) )
        return false;
    return CORE::WriteFileAtomically( path, zip.data(), (CORE::UInt32) zip.size(), true );
}

/*-------------------------------------------------------------------------*/


}; /* namespace TESTFIXTURE */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_TESTAPP_TESTZIPFIXTURE_H ? */
