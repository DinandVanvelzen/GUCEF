/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/ 

#include <assert.h>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#include "CDynamicBufferAccess.h"      /* definition of the class implemented here */

#ifndef GUCEF_CORE_GUCEF_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_GUCEF_ESSENTIALS_H
#endif /* GUCEF_CORE_GUCEF_ESSENTIALS_H ? */ 

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CDynamicBufferAccess::CDynamicBufferAccess( void )
    : CIOAccess()  
    , CTSharedObjCreator< CDynamicBufferAccess, MT::CMutex >( this )
    , m_buffer( GUCEF_NULL ) 
    , m_carat( 0 )     
    , m_deleteBufferUponDestruction( false )
    , m_bufferWasConst( false )
    , m_hasOwnGrowthStrategy( false )
    , m_growthStrategy( CDynamicBuffer::GROWTHSTRATEGY_EXACT )
    , m_growthStrategyParam( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDynamicBufferAccess::CDynamicBufferAccess( CDynamicBuffer* buffer                               ,
                                            const bool deleteBufferUponDestruction /* = false */ )
    : CIOAccess()  
    , CTSharedObjCreator< CDynamicBufferAccess, MT::CMutex >( this )
    , m_buffer( buffer )                                          
    , m_carat( 0 )                                                 
    , m_deleteBufferUponDestruction( deleteBufferUponDestruction )
    , m_bufferWasConst( false )
    , m_hasOwnGrowthStrategy( false )
    , m_growthStrategy( CDynamicBuffer::GROWTHSTRATEGY_EXACT )
    , m_growthStrategyParam( 0 )
{GUCEF_TRACE;
        
    assert( m_buffer != GUCEF_NULL );                    
}

/*-------------------------------------------------------------------------*/

CDynamicBufferAccess::CDynamicBufferAccess( CDynamicBuffer& buffer )
    : CIOAccess()  
    , CTSharedObjCreator< CDynamicBufferAccess, MT::CMutex >( this )
    , m_buffer( &buffer )
    , m_carat( 0 )                                                 
    , m_deleteBufferUponDestruction( false )
    , m_bufferWasConst( false )
    , m_hasOwnGrowthStrategy( false )
    , m_growthStrategy( CDynamicBuffer::GROWTHSTRATEGY_EXACT )
    , m_growthStrategyParam( 0 )
{GUCEF_TRACE;

    assert( m_buffer != GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CDynamicBufferAccess::CDynamicBufferAccess( CDynamicBuffer* buffer                              ,
                                            const bool deleteBufferUponDestruction              ,
                                            const CDynamicBuffer::TGrowthStrategy growthStrategy ,
                                            const UInt32 growthStrategyParam                    )
    : CIOAccess()
    , CTSharedObjCreator< CDynamicBufferAccess, MT::CMutex >( this )
    , m_buffer( buffer )
    , m_carat( 0 )
    , m_deleteBufferUponDestruction( deleteBufferUponDestruction )
    , m_bufferWasConst( false )
    , m_hasOwnGrowthStrategy( true )
    , m_growthStrategy( growthStrategy )
    , m_growthStrategyParam( growthStrategyParam )
{GUCEF_TRACE;

    assert( m_buffer != GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CDynamicBufferAccess::CDynamicBufferAccess( CDynamicBuffer& buffer                              ,
                                            const CDynamicBuffer::TGrowthStrategy growthStrategy ,
                                            const UInt32 growthStrategyParam                    )
    : CIOAccess()
    , CTSharedObjCreator< CDynamicBufferAccess, MT::CMutex >( this )
    , m_buffer( &buffer )
    , m_carat( 0 )
    , m_deleteBufferUponDestruction( false )
    , m_bufferWasConst( false )
    , m_hasOwnGrowthStrategy( true )
    , m_growthStrategy( growthStrategy )
    , m_growthStrategyParam( growthStrategyParam )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDynamicBufferAccess::CDynamicBufferAccess( const CDynamicBuffer& buffer )
    : CIOAccess()
    , CTSharedObjCreator< CDynamicBufferAccess, MT::CMutex >( this )
    , m_buffer( const_cast< CDynamicBuffer* >( &buffer ) )
    , m_carat( 0 )                                                 
    , m_deleteBufferUponDestruction( false )
    , m_bufferWasConst( true )
    , m_hasOwnGrowthStrategy( false )
    , m_growthStrategy( CDynamicBuffer::GROWTHSTRATEGY_EXACT )
    , m_growthStrategyParam( 0 )
{GUCEF_TRACE;

    assert( m_buffer != GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CDynamicBufferAccess::~CDynamicBufferAccess()
{GUCEF_TRACE;

    Close();

    if ( m_deleteBufferUponDestruction )
    {
        GUCEF_DELETE m_buffer;
        m_buffer = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDynamicBufferAccess::LoadContentFromFile( const CString& filePath   ,
                                           const UInt32 offsetInFile ,
                                           const Int32 bytesToRead   )
{GUCEF_TRACE;

    Close();

    if ( m_deleteBufferUponDestruction )
    {
        GUCEF_DELETE m_buffer;
        m_buffer = GUCEF_NULL;
    }
    
    m_buffer = GUCEF_NEW CDynamicBuffer();
    m_bufferWasConst = false;
    if ( m_buffer->LoadContentFromFile( filePath, offsetInFile, bytesToRead ) )
    {
        m_deleteBufferUponDestruction = true;
        return true;
    }

    GUCEF_DELETE m_buffer;
    m_buffer = GUCEF_NULL;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CDynamicBufferAccess::Unlink( void )
{GUCEF_TRACE;

    LinkTo( (const void*) GUCEF_NULL, (UInt32) 0 );
}

/*-------------------------------------------------------------------------*/

void
CDynamicBufferAccess::LinkTo( CDynamicBuffer* externalBuffer   ,
                              bool deleteBufferUponDestruction )
{GUCEF_TRACE;

    Unlink();

    m_deleteBufferUponDestruction = deleteBufferUponDestruction;
    m_buffer = externalBuffer;
    m_bufferWasConst = false;
}

/*-------------------------------------------------------------------------*/

void
CDynamicBufferAccess::LinkTo( const void* externalBuffer ,
                              UInt32 bufferSize          )
{GUCEF_TRACE;

    Close();

    if ( m_deleteBufferUponDestruction )
    {
        GUCEF_DELETE m_buffer;        
    }
    m_buffer = GUCEF_NULL;
    
    if ( GUCEF_NULL != externalBuffer && bufferSize != 0 )
    {
        m_buffer = GUCEF_NEW CDynamicBuffer();
        m_deleteBufferUponDestruction = true;
        m_bufferWasConst = true;
        m_buffer->LinkTo( externalBuffer, bufferSize );    
    }
}

/*-------------------------------------------------------------------------*/

void 
CDynamicBufferAccess::Open( void )
{GUCEF_TRACE;

    m_carat = 0;
}

/*-------------------------------------------------------------------------*/

void 
CDynamicBufferAccess::Close( void )
{GUCEF_TRACE;

    m_carat = 0;
}

/*-------------------------------------------------------------------------*/

bool 
CDynamicBufferAccess::Opened( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

CString 
CDynamicBufferAccess::ReadLine( void )
{GUCEF_TRACE;

    CString returnString;
    const char* bufferStr = static_cast< const char* >( m_buffer->GetConstBufferPtr() );
    while ( m_carat+1 < m_buffer->GetDataSize() )
    {
        if ( ( bufferStr[ m_carat ] == '\n' ) ||
             ( bufferStr[ m_carat ] == '\r' ) )
        {
            ++m_carat;
            return returnString;
        }
        returnString += bufferStr[ m_carat ];
        ++m_carat;
    }
    
    // at the end of the data, or left where it is when that is beyond it
    if ( m_carat < m_buffer->GetDataSize() )
        m_carat = m_buffer->GetDataSize();
    return returnString;
}

/*-------------------------------------------------------------------------*/

CString 
CDynamicBufferAccess::ReadString( void )
{GUCEF_TRACE;

    CString returnString;
    const char* bufferStr = static_cast< const char* >( m_buffer->GetConstBufferPtr() );
    while ( m_carat+1 < m_buffer->GetDataSize() )
    {
        if ( ( bufferStr[ m_carat ] == '\0' ) ||
             ( bufferStr[ m_carat ] == ' ' )  ||
             ( bufferStr[ m_carat ] == '\t' ) ||
             ( bufferStr[ m_carat ] == '\n' ) ||
             ( bufferStr[ m_carat ] == '\r' ) )
        {
            ++m_carat;
            return returnString;
        }
        returnString += bufferStr[ m_carat ];
        ++m_carat;
    }
    
    // at the end of the data, or left where it is when that is beyond it
    if ( m_carat < m_buffer->GetDataSize() )
        m_carat = m_buffer->GetDataSize();
    return returnString;
}

/*-------------------------------------------------------------------------*/

UInt32 
CDynamicBufferAccess::Read( void *dest      ,
                            UInt32 esize    ,
                            UInt32 elements )
{GUCEF_TRACE;

    // as fread(): elements of no size are no elements
    if ( 0 == esize )
        return 0;

    UInt32 bytesCopied = m_buffer->CopyTo( m_carat        , 
                                           esize*elements , 
                                           dest           );
    m_carat += bytesCopied;
    return bytesCopied / esize;
}

/*-------------------------------------------------------------------------*/

UInt64 
CDynamicBufferAccess::Tell( void ) const
{GUCEF_TRACE;

    return m_carat;
}

/*-------------------------------------------------------------------------*/

Int32 
CDynamicBufferAccess::Seek( Int64 offset ,
                            Int32 origin )
{GUCEF_TRACE;

    switch ( origin )
    {
        // As fseek(): before the start fails, beyond the end is allowed. Reads there return nothing and a write
        // there first fills the gap with zeros. The position is 32 bits, as the buffer
        case SEEK_CUR :
        {
            return SetCarat( (Int64) m_carat + offset ) ? 0 : -1;
        }
        case SEEK_SET :
        {
            return SetCarat( offset ) ? 0 : -1;
        }
        case SEEK_END :
        {
            return SetCarat( (Int64) m_buffer->GetDataSize() + offset ) ? 0 : -1;
        }
        default :
        {
            return -1;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CDynamicBufferAccess::SetCarat( Int64 position )
{GUCEF_TRACE;

    if ( position < 0 || position > (Int64) GUCEF_UINT32MAX )
        return false;
    m_carat = (UInt64) position;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32 
CDynamicBufferAccess::Setpos( UInt64 position )
{GUCEF_TRACE;

    // as fsetpos(): 0 on success, any position the buffer can address, also beyond the data
    if ( position > GUCEF_UINT32MAX )
        return 1;
    return SetCarat( (Int64) position ) ? 0 : 1;
}

/*-------------------------------------------------------------------------*/

char 
CDynamicBufferAccess::GetChar( void )
{GUCEF_TRACE;

    if ( m_carat < m_buffer->GetDataSize() )
    {       
        char retValue = *( static_cast< const char* >( m_buffer->GetConstBufferPtr() ) + m_carat );
        ++m_carat;
        return retValue;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

bool 
CDynamicBufferAccess::Eof( void ) const
{GUCEF_TRACE;

    return m_carat >= m_buffer->GetDataSize();
}

/*-------------------------------------------------------------------------*/

bool 
CDynamicBufferAccess::IsReadable( void ) const
{GUCEF_TRACE;

    return m_buffer != GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool 
CDynamicBufferAccess::IsWriteable( void ) const
{GUCEF_TRACE;

    return !m_bufferWasConst && ( m_buffer != GUCEF_NULL ) && ( !m_buffer->IsLinked() );
}

/*-------------------------------------------------------------------------*/
       
UInt32 
CDynamicBufferAccess::Write( const void* srcdata ,
                             UInt32 esize        ,
                             UInt32 elements     )
{GUCEF_TRACE;

    // as fwrite(): elements of no size are no elements
    if ( 0 != esize && IsWriteable() )
    {
        if ( m_hasOwnGrowthStrategy )
            m_buffer->EnsureBufferSizeForGrowth( m_carat + esize*elements, m_growthStrategy, m_growthStrategyParam );

        // A write beyond the data fills the gap with zeros first, as a file does
        static const UInt8 zeros[ 256 ] = { 0 };
        while ( m_buffer->GetDataSize() < m_carat )
        {
            const UInt32 gap = (UInt32) m_carat - m_buffer->GetDataSize();
            const UInt32 chunk = gap < sizeof( zeros ) ? gap : (UInt32) sizeof( zeros );
            if ( chunk != m_buffer->CopyFrom( m_buffer->GetDataSize(), chunk, zeros ) )
                return 0;
        }

        UInt32 bytesWritten = m_buffer->CopyFrom( m_carat        , 
                                                  esize*elements ,
                                                  srcdata        );
        m_carat += bytesWritten;
        return bytesWritten / esize;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

void
CDynamicBufferAccess::SetGrowthStrategy( CDynamicBuffer::TGrowthStrategy growthStrategy, UInt32 growthStrategyParam )
{GUCEF_TRACE;

    m_hasOwnGrowthStrategy = true;
    m_growthStrategy = growthStrategy;
    m_growthStrategyParam = growthStrategyParam;
}

/*-------------------------------------------------------------------------*/

void
CDynamicBufferAccess::UseBufferGrowthStrategy( void )
{GUCEF_TRACE;

    m_hasOwnGrowthStrategy = false;
}

/*-------------------------------------------------------------------------*/

bool
CDynamicBufferAccess::HasOwnGrowthStrategy( void ) const
{GUCEF_TRACE;

    return m_hasOwnGrowthStrategy;
}

/*-------------------------------------------------------------------------*/

UInt64
CDynamicBufferAccess::Write( CORE::CIOAccess& sourceData ,
                             Int64 bytesToWrite          )
{GUCEF_TRACE;

    return CIOAccess::Write( sourceData, bytesToWrite );
}

/*-------------------------------------------------------------------------*/

bool 
CDynamicBufferAccess::IsValid( void )
{GUCEF_TRACE;

    return m_buffer != GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDynamicBufferAccess::Flush( void )
{GUCEF_TRACE;

    // no-op
}

/*-------------------------------------------------------------------------*/

UInt64 
CDynamicBufferAccess::GetSize( void ) const
{GUCEF_TRACE;

    return m_buffer->GetDataSize();          
}

/*-------------------------------------------------------------------------*/

CICloneable* 
CDynamicBufferAccess::Clone( void ) const
{GUCEF_TRACE;

    // A clone is an access of its own: it owns a copy of the data, so it does not depend on the lifetime of this
    // access or of the buffer, and starts at offset 0 as a newly opened access does
    if ( GUCEF_NULL == m_buffer )
        return GUCEF_NULL;
    CDynamicBufferAccess* clone = GUCEF_NEW CDynamicBufferAccess( GUCEF_NEW CDynamicBuffer( *m_buffer ), true );
    if ( m_hasOwnGrowthStrategy )
        clone->SetGrowthStrategy( m_growthStrategy, m_growthStrategyParam );
    return clone;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
