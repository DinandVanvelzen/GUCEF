// Uses gucefCORE through its package and prints the GUCEF libraries of the process, one per line, as
// "loaded: <file name without version>", so that builds against different package feeds can be compared.
#include <cstdio>
#include <fstream>
#include <set>
#include <string>

#include "gucefCORE.h"

int main( void )
{
    GUCEF::CORE::CCoreGlobal* coreGlobal = GUCEF::CORE::CCoreGlobal::Instance();
    if ( NULL == coreGlobal )
        return 1;

    std::set< std::string > loaded;
    std::ifstream maps( "/proc/self/maps" );
    std::string line;
    while ( std::getline( maps, line ) )
    {
        size_t slash = line.rfind( '/' );
        if ( std::string::npos == slash )
            continue;
        std::string file = line.substr( slash + 1 );
        if ( file.compare( 0, 8, "libgucef" ) != 0 )
            continue;
        // libgucefCORE_d.so.0.1.0.0 and libgucefCORE.so are the same library
        size_t so = file.find( ".so" );
        if ( std::string::npos != so )
            file = file.substr( 0, so );
        if ( file.size() > 2 && "_d" == file.substr( file.size() - 2 ) )
            file = file.substr( 0, file.size() - 2 );
        loaded.insert( file );
    }
    for ( std::set< std::string >::const_iterator i = loaded.begin(); i != loaded.end(); ++i )
        std::printf( "loaded: %s\n", i->c_str() );

    return 0;
}
