/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#include "gucefCORE_CVariantBinarySerializer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
CVariantBinarySerializer::Serialize( const CVariant& var, UInt32 currentTargetOffset, CDynamicBuffer& target, UInt32& bytesWritten )
{GUCEF_TRACE;
    
    try
    {
        UInt32 nrOfBytesWritten = 0;
    
        UInt8 typeId = var.GetTypeId();
        nrOfBytesWritten = target.CopyFrom( currentTargetOffset, sizeof(typeId), &typeId );
        currentTargetOffset += nrOfBytesWritten;
        bytesWritten += nrOfBytesWritten;

        // early exit for unknown type, think of this as a placeholder for a nil value
        if ( GUCEF_DATATYPE_UNKNOWN == typeId )
            return true;

        // if a variable length is possible we need to prefix the size
        UInt32 payloadSize = var.ByteSize();
        if ( var.UsesDynamicMemory() )
        {        
            nrOfBytesWritten = target.CopyFrom( currentTargetOffset, sizeof(payloadSize), &payloadSize );
            currentTargetOffset += nrOfBytesWritten;
            bytesWritten += nrOfBytesWritten;

            if ( nrOfBytesWritten != sizeof(payloadSize) )
            {
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:Serialize: payloadSize (" + ToString( payloadSize ) + ") was not written correctly. " + 
                    ToString( (UInt32) sizeof(payloadSize) ) + " bytes expected, " + ToString( (UInt32) sizeof(nrOfBytesWritten) ) + " bytes written" );
                return false;
            }
        }

        nrOfBytesWritten = target.CopyFrom( currentTargetOffset, payloadSize, var.GetPayloadPtr() );
        currentTargetOffset += nrOfBytesWritten;
        bytesWritten += nrOfBytesWritten;

        if ( nrOfBytesWritten != payloadSize )
        {
            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:Serialize: payload of payloadSize " + ToString( payloadSize ) + " bytes was not written correctly. " + 
                ToString( (UInt32) sizeof(nrOfBytesWritten) ) + " bytes were written" );
            return false;
        }

        return true;
    }   
    catch ( const std::exception& e )    
    {
        GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, CString( "VariantBinarySerializer:Serialize: caught exception: " ) + e.what()  );
        return false;
    } 
}

/*-------------------------------------------------------------------------*/

bool 
CVariantBinarySerializer::Serialize( const CVariant& var, CIOAccess& access, UInt32& bytesWritten )
{GUCEF_TRACE;
    
    try
    {
        UInt8 typeId = var.GetTypeId();
        if ( !access.WriteValue( typeId ) )
            return false;
        bytesWritten += sizeof( typeId );

        // early exit for unknown type, think of this as a placeholder for a nil value
        if ( GUCEF_DATATYPE_UNKNOWN == typeId )
            return true;

        // if a variable length is possible we need to prefix the size
        UInt32 payloadSize = var.ByteSize();
        if ( var.UsesDynamicMemory() )
        {        
            if ( !access.WriteValue( payloadSize ) )
            {
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:Serialize: payloadSize (" + ToString( payloadSize ) + ") was not written correctly" );
                return false;
            }
            bytesWritten += sizeof( payloadSize );
        }

        if ( 0 != payloadSize && 1 != access.Write( var.GetPayloadPtr(), payloadSize, 1 ) )
        {
            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:Serialize: payload of payloadSize " + ToString( payloadSize ) + " bytes was not written correctly" );
            return false;
        }
        bytesWritten += payloadSize;
        return true;
    }   
    catch ( const std::exception& e )    
    {
        GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, CString( "VariantBinarySerializer:Serialize: caught exception: " ) + e.what() );
        return false;
    } 
}

/*-------------------------------------------------------------------------*/

bool 
CVariantBinarySerializer::SerializeRaw( const CVariant& var, UInt32 currentTargetOffset, CDynamicBuffer& target, UInt32& bytesWritten )
{GUCEF_TRACE;

    try
    {
        UInt32 payloadSize = var.ByteSize();
        UInt32 nrOfBytesWritten = target.CopyFrom( currentTargetOffset, payloadSize, var.GetPayloadPtr() );

        bytesWritten += nrOfBytesWritten;

        if ( nrOfBytesWritten != payloadSize )
        {
            GUCEF_WARNING_LOG(LOGLEVEL_NORMAL, "VariantBinarySerializer:SerializeRaw: payload of payloadSize " + ToString( payloadSize ) + " bytes was not written correctly. " +
                ToString( nrOfBytesWritten ) + " bytes were written" );
            return false;
        }

        return true;
    }
    catch ( const std::exception& e )
    {
        GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, CString( "VariantBinarySerializer:SerializeRaw: caught exception: " ) + e.what() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool 
CVariantBinarySerializer::SerializeRaw( const CVariant& var, CIOAccess& access, UInt32& bytesWritten )
{GUCEF_TRACE;

    try
    {
        // the IO access write mimics fwrite: it returns the number of elements written, here 1 element of payloadSize bytes
        UInt32 payloadSize = var.ByteSize();
        if ( 0 == payloadSize )
            return true;
        UInt32 nrOfBytesWritten = 1 == access.Write( var.GetPayloadPtr(), payloadSize, 1 ) ? payloadSize : 0;

        bytesWritten += nrOfBytesWritten;

        if ( nrOfBytesWritten != payloadSize )
        {
            GUCEF_WARNING_LOG(LOGLEVEL_NORMAL, "VariantBinarySerializer:SerializeRaw: payload of payloadSize " + ToString( payloadSize ) + " bytes was not written correctly. " +
                ToString( nrOfBytesWritten ) + " bytes were written" );
            return false;
        }

        return true;
    }
    catch ( const std::exception& e )
    {
        GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, CString( "VariantBinarySerializer:SerializeRaw: caught exception: " ) + e.what() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool 
CVariantBinarySerializer::Deserialize( CVariant& var                , 
                                       UInt32 currentSourceOffset   , 
                                       const CDynamicBuffer& source , 
                                       bool linkWherePossible       , 
                                       UInt32& bytesRead            ,
                                       bool allowMemoryAddresses    )
{GUCEF_TRACE;

    try
    {
        var.Clear();

        // At the end of the data there is no value: the normal end of a reader that reads until a read fails, so it
        // is not logged. An offset beyond the end is a mistake of the caller. A value that is cut short or whose size
        // does not fit the data is corruption and is reported below
        UInt32 bufferDataSize = source.GetDataSize();
        if ( currentSourceOffset >= bufferDataSize )
        {
            if ( currentSourceOffset > bufferDataSize )
            {
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:Deserialize: Invalid starting offset given of " <<
                    currentSourceOffset << " bytes. Available data= " << bufferDataSize );
            }
            return false;
        }

        UInt8 typeId = source.ReadValue< UInt8 >( currentSourceOffset );
        currentSourceOffset += sizeof( typeId );
        bytesRead += sizeof( typeId );

        // early exit for unknown type, think of this as a placeholder for a nil value
        if ( GUCEF_DATATYPE_UNKNOWN == typeId )
            return true;

        if ( !allowMemoryAddresses && CVariant::IsMemoryAddress( typeId ) )
        {
            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:Deserialize: Refusing a value of type " << CVariant::TypeNameForTypeId( typeId ) );
            return false;
        }

        if ( CVariant::UsesDynamicMemory( typeId ) )
        {
            UInt32 payloadSize = source.ReadValue< UInt32 >( currentSourceOffset );
            currentSourceOffset += sizeof( payloadSize );
            bytesRead += sizeof( payloadSize );

            UInt32 availableBytesLeft = bufferDataSize - currentSourceOffset;
            if ( payloadSize > availableBytesLeft )
            {
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:Deserialize: Invalid payloadSize of " <<
                    payloadSize << " bytes. Available data= " << availableBytesLeft );
                return false;
            }
            if ( !CVariant::IsValidPayloadSizeForType( typeId, payloadSize ) )
            {
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:Deserialize: Invalid payloadSize of " <<
                    payloadSize << " bytes for " << CVariant::TypeNameForTypeId( typeId ) );
                return false;
            }

            if ( var.Set( source.GetConstBufferPtr( currentSourceOffset ), payloadSize, typeId, linkWherePossible ) )
            {
                bytesRead += payloadSize;
                return true;
            }
            else
            {
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:Deserialize: Failed to set payloadSize " <<
                    payloadSize << " bytes on variant as " << CVariant::TypeNameForTypeId( typeId ) );
                bytesRead += var.ByteSize();
                return false;
            }
        }
        else
        {
            UInt32 payloadSize = GucefByteSizeOfFixedSizeType( typeId );
            UInt32 availableBytesLeft = bufferDataSize - currentSourceOffset;
            if ( payloadSize > availableBytesLeft )
            {
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:Deserialize: Truncated payload of " << CVariant::TypeNameForTypeId( typeId ) <<
                    ", " << payloadSize << " bytes needed. Available data= " << availableBytesLeft );
                return false;
            }

            bool result = var.Set( source.GetConstBufferPtr( currentSourceOffset ), payloadSize, typeId, linkWherePossible );
            bytesRead += var.ByteSize();
            return result;
        }
    }   
    catch ( const std::exception& e )    
    {
        GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:Deserialize: caught exception: " << e.what() );
        return false;
    } 
}

/*-------------------------------------------------------------------------*/

bool 
CVariantBinarySerializer::DeserializeRaw( CVariant& var                , 
                                          UInt8 varType                , 
                                          UInt32 currentSourceOffset   , 
                                          const CDynamicBuffer& source , 
                                          bool linkWherePossible       , 
                                          UInt32& bytesRead            ,
                                          UInt32 dataSizeIfDynamic     ,
                                          bool allowMemoryAddresses    )
{GUCEF_TRACE;

    try
    {
        var.Clear();

        // early exit for unknown type, think of this as a placeholder for a nil value
        if ( GUCEF_DATATYPE_UNKNOWN == varType )
            return true;

        if ( !allowMemoryAddresses && CVariant::IsMemoryAddress( varType ) )
        {
            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:DeserializeRaw: Refusing a value of type " << CVariant::TypeNameForTypeId( varType ) );
            return false;
        }

        UInt32 dataSize = dataSizeIfDynamic;
        if ( !CVariant::UsesDynamicMemory( varType ) )
            dataSize = GucefByteSizeOfFixedSizeType( varType );

        UInt32 bufferDataSize = source.GetDataSize();
        if ( currentSourceOffset > bufferDataSize || dataSize > bufferDataSize - currentSourceOffset )
        {
            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:DeserializeRaw: " << dataSize << " bytes of " << CVariant::TypeNameForTypeId( varType ) <<
                " needed at offset " << currentSourceOffset << " but the available data is " << bufferDataSize << " bytes" );
            return false;
        }
        if ( !CVariant::IsValidPayloadSizeForType( varType, dataSize ) )
        {
            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:DeserializeRaw: Invalid size of " << dataSize << " bytes for " << CVariant::TypeNameForTypeId( varType ) );
            return false;
        }

        if ( var.Set( source.GetConstBufferPtr( currentSourceOffset ), dataSize, varType, linkWherePossible ) )
        {
            bytesRead += dataSize;
            return true;
        }
        else
        {
            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:DeserializeRaw: Failed to set payloadSize " + 
                ToString( dataSize ) + " bytes on variant as " + CVariant::TypeNameForTypeId( varType ) );
            bytesRead += var.ByteSize();
            return false;
        }
    }   
    catch ( const std::exception& e )    
    {
        GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, CString( "VariantBinarySerializer:DeserializeRaw: caught exception: " ) + e.what()  );
        return false;
    } 
}

/*-------------------------------------------------------------------------*/

bool 
CVariantBinarySerializer::DeserializeRaw( CVariant& var            , 
                                          UInt8 varType            , 
                                          CIOAccess& source        ,  
                                          UInt32& bytesRead        ,
                                          UInt32 dataSizeIfDynamic ,
                                          bool allowMemoryAddresses )
{GUCEF_TRACE;

    try
    {
        var.Clear();

        // early exit for unknown type, think of this as a placeholder for a nil value
        if ( GUCEF_DATATYPE_UNKNOWN == varType )
            return true;

        if ( !allowMemoryAddresses && CVariant::IsMemoryAddress( varType ) )
        {
            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:DeserializeRaw: Refusing a value of type " << CVariant::TypeNameForTypeId( varType ) );
            return false;
        }

        UInt32 dataSize = dataSizeIfDynamic;
        if ( CVariant::UsesDynamicMemory( varType ) )
        {
            if ( !CVariant::IsValidPayloadSizeForType( varType, dataSize ) )
            {
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:DeserializeRaw: Invalid size of " << dataSize << " bytes for " << CVariant::TypeNameForTypeId( varType ) );
                return false;
            }
            if ( 0 == dataSize )
                return var.Set( GUCEF_NULL, 0, varType, false );

            // the memory follows the data that is there, the size can be anything
            static const UInt32 maxPartSize = 1024 * 1024;
            if ( dataSize <= maxPartSize )
            {
                void* targetBuf = var.PreAllocateDynamicMemory( dataSize, varType );
                if ( GUCEF_NULL == targetBuf )
                    return false;
                const UInt32 partBytesRead = source.Read( targetBuf, 1, dataSize );
                bytesRead += partBytesRead;
                if ( partBytesRead == dataSize )
                    return true;

                var.Clear();
                GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:DeserializeRaw: Failed to read " <<
                    dataSize << " bytes for dynamic data type " << CVariant::TypeNameForTypeId( varType ) <<
                    ". Only " << partBytesRead << " bytes were read" );
                return false;
            }

            CDynamicBuffer data( maxPartSize, true );
            while ( data.GetDataSize() < dataSize )
            {
                const UInt32 offset = data.GetDataSize();
                const UInt32 partSize = dataSize - offset < maxPartSize ? dataSize - offset : maxPartSize;
                if ( data.GetBufferSize() - offset < partSize && !data.SetBufferSize( offset + partSize ) )
                    break;
                const UInt32 partBytesRead = source.Read( data.GetBufferPtr( offset ), 1, partSize );
                bytesRead += partBytesRead;
                data.SetDataSize( offset + partBytesRead );
                if ( partBytesRead < partSize )
                    break;
            }
            if ( data.GetDataSize() == dataSize )
            {
                if ( var.TransferOwnershipFrom( data ) )
                {
                    var.OverrideTypeId( varType );
                    return true;
                }
                return false;
            }

            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:DeserializeRaw: Failed to read " <<
                dataSize << " bytes for dynamic data type " << CVariant::TypeNameForTypeId( varType ) <<
                ". Only " << data.GetDataSize() << " bytes were read" );
            return false;
        }
        else
        {
            // the variant checks the type and the value
            UInt8 data[ sizeof( TVariantData ) ] = { 0 };
            dataSize = GucefByteSizeOfFixedSizeType( varType );
            if ( dataSize > sizeof( data ) )
                return false;
            UInt32 srcBytesRead = dataSize > 0 ? source.Read( data, 1, dataSize ) : 0;
            bytesRead += srcBytesRead;
            if ( srcBytesRead == dataSize )
                return var.Set( data, dataSize, varType, false );

            GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "VariantBinarySerializer:DeserializeRaw: Failed to read " <<
                dataSize << " bytes for data type " << CVariant::TypeNameForTypeId( varType ) <<
                ". Only " << srcBytesRead << " bytes were read" );
            return false;
        }
    }   
    catch ( const std::exception& e )    
    {
        GUCEF_EXCEPTION_LOG( LOGLEVEL_NORMAL, CString( "VariantBinarySerializer:DeserializeRaw: caught exception: " ) + e.what()  );
        return false;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
