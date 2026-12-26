/*
 *  dstorepluginPROTOBUF: Plugin adding the ability to use libprotobuf for the protobuf format
 *
 *  Copyright (C) 1998 - 2025.  Dinand Vanvelzen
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

#ifndef GUCEF_DSTOREPLUGIN_PROTOBUF_CRESOURCEWRITINGINFO_H
#define GUCEF_DSTOREPLUGIN_PROTOBUF_CRESOURCEWRITINGINFO_H

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

/*-------------------------------------------------------------------------*/

class GUCEF_HIDDEN CResourceWritingInfo
{
    public:

    struct SMessageContext
    {
        google::protobuf::Message* message;                    
        const google::protobuf::Descriptor* descriptor;       
        const google::protobuf::FieldDescriptor* fieldDesc;   
        std::string nodeName;

        SMessageContext( void )
            : message( GUCEF_NULL )
            , descriptor( GUCEF_NULL )
            , fieldDesc( GUCEF_NULL )
            , nodeName()
        {}
    };

    TIOAccess* m_access;
    CDataDrivenCodecInfo* m_codecInfo;
    google::protobuf::Message* m_rootMessage;
    GUCEF::vector< SMessageContext > m_contextStack;
    GUCEF::map< const google::protobuf::Message*, GUCEF::set< int > > m_trackedFields;
    bool m_hasError;
    std::string m_errorMessage;

    void SetError( const std::string& message )
    {GUCEF_TRACE;

        m_hasError = true;
        m_errorMessage = message;
        GUCEF_C_ERROR_LOG( g_libApi, GUCEF_LOGLEVEL_NORMAL, message.c_str() );
    }

    bool Init( CDataDrivenCodecInfo* codecInfo ,
               TIOAccess* access               )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == codecInfo || 
             GUCEF_NULL == access     )
        {
            SetError( "CResourceWritingInfo:Init: Invalid parameters" );
            return false;
        }

        m_access = access;
        m_codecInfo = codecInfo;

        if ( GUCEF_NULL == m_codecInfo->m_message )
        {
            SetError( "CResourceWritingInfo:Init: No message prototype available" );
            return false;
        }

        m_rootMessage = m_codecInfo->m_message->New();
        if ( GUCEF_NULL == m_rootMessage )
        {
            SetError( "CResourceWritingInfo:Init: Failed to create new message instance" );
            return false;
        }

        return true;
    }

    google::protobuf::Message* CurrentMessage( void ) const
    {GUCEF_TRACE;

        if ( !m_contextStack.empty() )
            return m_contextStack.back().message;
        return GUCEF_NULL;
    }

    const google::protobuf::Descriptor* CurrentDescriptor( void ) const
    {GUCEF_TRACE;

        if ( !m_contextStack.empty() )
            return m_contextStack.back().descriptor;
        return GUCEF_NULL;
    }

    void PushContext( google::protobuf::Message* msg                      ,
                      const google::protobuf::Descriptor* desc            ,
                      const google::protobuf::FieldDescriptor* fieldDesc ,
                      const std::string& nodeName                         )
    {GUCEF_TRACE;

        SMessageContext ctx;
        ctx.message = msg;
        ctx.descriptor = desc;
        ctx.fieldDesc = fieldDesc;
        ctx.nodeName = nodeName;
        m_contextStack.push_back( ctx );
    }

    void PopContext( void )
    {GUCEF_TRACE;

        if ( !m_contextStack.empty() )
            m_contextStack.pop_back();
    }

    /**
     *  Zero-copy pointer and length of a text value up to its terminator. False for a value of another type.
     *  Numbers of the other byte order, decimals, fractions, dates, timestamps and UTF16/UTF32 text reach a plugin
     *  as native numbers and UTF8 text, see TDSTOREPLUGFPTR_Store_Node_Att
     */
    static bool GetVariantTextSpan( const TVariantData& v, const char*& data, size_t& len )
    {GUCEF_TRACE;

        switch ( v.containedType )
        {
            case GUCEF_DATATYPE_ASCII_STRING:
            case GUCEF_DATATYPE_UTF8_STRING:
            case GUCEF_DATATYPE_BOOLEAN_ASCII_STRING:
            case GUCEF_DATATYPE_BOOLEAN_UTF8_STRING:
            case GUCEF_DATATYPE_DATETIME_ISO8601_ASCII_STRING:
            case GUCEF_DATATYPE_DATETIME_ISO8601_UTF8_STRING:
            {
                data = v.union_data.heap_data.union_data.char_heap_data;
                if ( GUCEF_NULL != data )
                {
                    const void* terminator = memchr( data, '\0', v.union_data.heap_data.heap_data_size );
                    len = GUCEF_NULL != terminator ? static_cast< size_t >( static_cast< const char* >( terminator ) - data ) : static_cast< size_t >( v.union_data.heap_data.heap_data_size );
                }
                else
                {
                    len = 0;
                }
                return true;
            }
            default:
                return false;
        }
    }

    /**
     *  The characters of a value of a text type, up to their terminator. False for a value of another type.
     *  Numbers of the other byte order, decimals, fractions, dates, timestamps and UTF16/UTF32 text reach a plugin
     *  as native numbers and UTF8 text, see TDSTOREPLUGFPTR_Store_Node_Att
     */
    static bool TextOfVariant( const TVariantData& v, std::string& text )
    {GUCEF_TRACE;

        const char* data = GUCEF_NULL;
        size_t len = 0;
        if ( !GetVariantTextSpan( v, data, len ) )
            return false;
        text.clear();
        if ( GUCEF_NULL != data && len > 0 )
            text.assign( data, len );
        return true;
    }

    /** Case-insensitive comparison of a character span against a lower-case ASCII literal */
    static bool SpanEqualsIgnoreCase( const char* data, size_t len, const char* lowerLiteral )
    {
        size_t i = 0;
        while ( i < len && '\0' != lowerLiteral[ i ] )
        {
            if ( static_cast< char >( tolower( static_cast< unsigned char >( data[ i ] ) ) ) != lowerLiteral[ i ] )
                return false;
            ++i;
        }
        return i == len && '\0' == lowerLiteral[ i ];
    }

    /** The sign and magnitude of a decimal integer in text: an optional sign followed by digits only */
    static bool ParseInteger( const char* text, size_t len, bool& isNegative, UInt64& magnitude )
    {GUCEF_TRACE;

        size_t i = 0;
        isNegative = false;
        if ( i < len && ( '-' == text[ i ] || '+' == text[ i ] ) )
            isNegative = '-' == text[ i++ ];
        if ( i == len )
            return false;

        magnitude = 0;
        for ( ; i<len; ++i )
        {
            if ( text[ i ] < '0' || text[ i ] > '9' )
                return false;
            const UInt64 digit = static_cast< UInt64 >( text[ i ] - '0' );
            if ( magnitude > ( (std::numeric_limits< UInt64 >::max)() - digit ) / 10 )
                return false;
            magnitude = magnitude * 10 + digit;
        }
        return true;
    }

    /** The value as a whole number, as sign and magnitude. False when it is not one */
    static bool VariantAsInteger( const TVariantData& v, bool& isNegative, UInt64& magnitude )
    {GUCEF_TRACE;

        Int64 signedValue = 0;
        switch ( v.containedType )
        {
            case GUCEF_DATATYPE_INT8:          signedValue = v.union_data.int8_data; break;
            case GUCEF_DATATYPE_INT16:         signedValue = v.union_data.int16_data; break;
            case GUCEF_DATATYPE_INT32:         signedValue = v.union_data.int32_data; break;
            case GUCEF_DATATYPE_INT64:         signedValue = v.union_data.int64_data; break;
            case GUCEF_DATATYPE_UINT8:         isNegative = false; magnitude = v.union_data.uint8_data; return true;
            case GUCEF_DATATYPE_UINT16:        isNegative = false; magnitude = v.union_data.uint16_data; return true;
            case GUCEF_DATATYPE_UINT32:        isNegative = false; magnitude = v.union_data.uint32_data; return true;
            case GUCEF_DATATYPE_UINT64:        isNegative = false; magnitude = v.union_data.uint64_data; return true;
            case GUCEF_DATATYPE_BOOLEAN_INT32: signedValue = 0 != v.union_data.int32_data ? 1 : 0; break;
            case GUCEF_DATATYPE_FLOAT32:
            case GUCEF_DATATYPE_FLOAT64:
            {
                const double number = GUCEF_DATATYPE_FLOAT32 == v.containedType ? v.union_data.float32_data : v.union_data.float64_data;
                const double twoToThe64 = 18446744073709551616.0;
                if ( !( number > -twoToThe64 && number < twoToThe64 ) || number != floor( number ) )
                    return false;
                isNegative = number < 0;
                magnitude = static_cast< UInt64 >( isNegative ? -number : number );
                return true;
            }
            default:
            {
                const char* data = GUCEF_NULL;
                size_t len = 0;
                return GetVariantTextSpan( v, data, len ) && ParseInteger( data, len, isNegative, magnitude );
            }
        }

        isNegative = signedValue < 0;
        magnitude = isNegative ? static_cast< UInt64 >( 0 ) - static_cast< UInt64 >( signedValue ) : static_cast< UInt64 >( signedValue );
        return true;
    }

    /** The value as a signed integer within the given bounds. False when it is not one */
    static bool VariantAsSigned( const TVariantData& v, Int64 minimum, Int64 maximum, Int64& value )
    {GUCEF_TRACE;

        bool isNegative = false;
        UInt64 magnitude = 0;
        if ( !VariantAsInteger( v, isNegative, magnitude ) )
            return false;
        if ( isNegative && 0 != magnitude )
        {
            if ( magnitude > static_cast< UInt64 >( 0 ) - static_cast< UInt64 >( minimum ) )
                return false;
            value = -static_cast< Int64 >( magnitude - 1 ) - 1;
            return true;
        }
        if ( magnitude > static_cast< UInt64 >( maximum ) )
            return false;
        value = static_cast< Int64 >( magnitude );
        return true;
    }

    /** The value as an unsigned integer up to the given bound. False when it is not one */
    static bool VariantAsUnsigned( const TVariantData& v, UInt64 maximum, UInt64& value )
    {GUCEF_TRACE;

        bool isNegative = false;
        if ( !VariantAsInteger( v, isNegative, value ) )
            return false;
        return ( !isNegative || 0 == value ) && value <= maximum;
    }

    static bool VariantAsDouble( const TVariantData& v, double& value )
    {GUCEF_TRACE;

        switch ( v.containedType )
        {
            case GUCEF_DATATYPE_FLOAT32: value = v.union_data.float32_data; return true;
            case GUCEF_DATATYPE_FLOAT64: value = v.union_data.float64_data; return true;
            default: break;
        }

        const char* data = GUCEF_NULL;
        size_t len = 0;
        if ( GetVariantTextSpan( v, data, len ) )
        {
            if ( 0 == len || GUCEF_NULL == data || isspace( static_cast< unsigned char >( data[ 0 ] ) ) )
                return false;
            char stackBuf[ 128 ];
            if ( len < sizeof( stackBuf ) )
            {
                memcpy( stackBuf, data, len );
                stackBuf[ len ] = '\0';
                char* parsedUpTo = GUCEF_NULL;
                value = strtod( stackBuf, &parsedUpTo );
                return parsedUpTo == stackBuf + len;
            }
            std::string text( data, len );
            char* parsedUpTo = GUCEF_NULL;
            value = strtod( text.c_str(), &parsedUpTo );
            return parsedUpTo == text.c_str() + text.size();
        }

        bool isNegative = false;
        UInt64 magnitude = 0;
        if ( !VariantAsInteger( v, isNegative, magnitude ) )
            return false;
        value = isNegative ? -static_cast< double >( magnitude ) : static_cast< double >( magnitude );
        return true;
    }

    /** Numbers: false when zero. Text: true, false, 1 or 0 */
    static bool VariantAsBool( const TVariantData& v, bool& value )
    {GUCEF_TRACE;

        const char* data = GUCEF_NULL;
        size_t len = 0;
        if ( GetVariantTextSpan( v, data, len ) )
        {
            if ( GUCEF_NULL == data )
                return false;
            value = SpanEqualsIgnoreCase( data, len, "true" ) || ( 1 == len && '1' == data[ 0 ] );
            return value || SpanEqualsIgnoreCase( data, len, "false" ) || ( 1 == len && '0' == data[ 0 ] );
        }

        double number = 0;
        if ( !VariantAsDouble( v, number ) )
            return false;
        value = 0 != number;
        return true;
    }

    /** The value as the text of a string field: text as it is, numbers and booleans in their usual notation */
    static bool VariantAsFieldText( const TVariantData& v, std::string& text )
    {GUCEF_TRACE;

        if ( TextOfVariant( v, text ) )
            return true;
        if ( GUCEF_DATATYPE_BOOLEAN_INT32 == v.containedType )
        {
            text = 0 != v.union_data.int32_data ? "true" : "false";
            return true;
        }

        char buf[ 64 ];
        if ( GUCEF_DATATYPE_FLOAT32 == v.containedType || GUCEF_DATATYPE_FLOAT64 == v.containedType )
        {
            const bool isFloat32 = GUCEF_DATATYPE_FLOAT32 == v.containedType;
            const double number = isFloat32 ? v.union_data.float32_data : v.union_data.float64_data;
            // the shortest text that reads back as the same number
            const int maxPrecision = isFloat32 ? 9 : 17;
            int written = 0;
            for ( int precision = isFloat32 ? 6 : 15; precision<=maxPrecision; ++precision )
            {
                written = snprintf( buf, sizeof( buf ), "%.*g", precision, number );
                const double readBack = strtod( buf, GUCEF_NULL );
                if ( isFloat32 ? static_cast< float >( readBack ) == static_cast< float >( number ) : readBack == number )
                    break;
            }
            if ( written > 0 )
                text.assign( buf, static_cast< size_t >( written < static_cast< int >( sizeof( buf ) ) ? written : static_cast< int >( sizeof( buf ) - 1 ) ) );
            else
                text.clear();
            return true;
        }
        else
        {
            bool isNegative = false;
            UInt64 magnitude = 0;
            if ( !VariantAsInteger( v, isNegative, magnitude ) )
                return false;
            const int written = snprintf( buf, sizeof( buf ), isNegative ? "-%llu" : "%llu", static_cast< unsigned long long >( magnitude ) );
            if ( written > 0 )
                text.assign( buf, static_cast< size_t >( written < static_cast< int >( sizeof( buf ) ) ? written : static_cast< int >( sizeof( buf ) - 1 ) ) );
            else
                text.clear();
            return true;
        }
    }

    /** The value as the bytes of a bytes field: binary data, or the characters of a text */
    static bool VariantAsBytes( const TVariantData& v, std::string& bytes )
    {GUCEF_TRACE;

        if ( GUCEF_DATATYPE_BINARY_BLOB == v.containedType )
        {
            bytes.clear();
            if ( GUCEF_NULL != v.union_data.heap_data.union_data.void_heap_data )
                bytes.assign( static_cast< const char* >( v.union_data.heap_data.union_data.void_heap_data ), v.union_data.heap_data.heap_data_size );
            return true;
        }
        if ( GUCEF_DATATYPE_BINARY_BSOB == v.containedType )
        {
            bytes.assign( reinterpret_cast< const char* >( v.union_data.bsob_data ), GUCEF_VARIANT_BSOB_SIZE );
            return true;
        }
        return TextOfVariant( v, bytes );
    }

    /** The member of the field's enumeration that the value names, by name or by number */
    static const google::protobuf::EnumValueDescriptor* VariantAsEnumValue( const TVariantData& v, const google::protobuf::EnumDescriptor* enumType )
    {GUCEF_TRACE;

        std::string name;
        if ( TextOfVariant( v, name ) )
        {
            const google::protobuf::EnumValueDescriptor* enumValue = enumType->FindValueByName( name );
            if ( GUCEF_NULL != enumValue )
                return enumValue;
        }

        Int64 number = 0;
        if ( !VariantAsSigned( v, (std::numeric_limits< Int32 >::min)(), (std::numeric_limits< Int32 >::max)(), number ) )
            return GUCEF_NULL;
        return enumType->FindValueByNumber( static_cast< int >( number ) );
    }

    /**
     *  Sets, or for a repeated field appends, the value converted to the type of the field.
     *  A value that cannot be converted to it leaves the field as it is
     *  @return whether the field has the value
     */
    bool SetFieldFromVariant( google::protobuf::Message* msg                     ,
                              const google::protobuf::FieldDescriptor* field     ,
                              const TVariantData* attvalue                       )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == msg || GUCEF_NULL == field || GUCEF_NULL == attvalue )
            return false;

        const google::protobuf::Reflection* reflection = msg->GetReflection();
        if ( GUCEF_NULL == reflection )
            return false;

        const bool isRepeated = field->is_repeated();
        bool isSet = false;
        switch ( field->type() )
        {
            case google::protobuf::FieldDescriptor::TYPE_INT32:
            case google::protobuf::FieldDescriptor::TYPE_SINT32:
            case google::protobuf::FieldDescriptor::TYPE_SFIXED32:
            {
                Int64 value = 0;
                isSet = VariantAsSigned( *attvalue, (std::numeric_limits< Int32 >::min)(), (std::numeric_limits< Int32 >::max)(), value );
                if ( isSet )
                {
                    if ( isRepeated )
                        reflection->AddInt32( msg, field, static_cast< Int32 >( value ) );
                    else
                        reflection->SetInt32( msg, field, static_cast< Int32 >( value ) );
                }
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_INT64:
            case google::protobuf::FieldDescriptor::TYPE_SINT64:
            case google::protobuf::FieldDescriptor::TYPE_SFIXED64:
            {
                Int64 value = 0;
                isSet = VariantAsSigned( *attvalue, (std::numeric_limits< Int64 >::min)(), (std::numeric_limits< Int64 >::max)(), value );
                if ( isSet )
                {
                    if ( isRepeated )
                        reflection->AddInt64( msg, field, value );
                    else
                        reflection->SetInt64( msg, field, value );
                }
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_UINT32:
            case google::protobuf::FieldDescriptor::TYPE_FIXED32:
            {
                UInt64 value = 0;
                isSet = VariantAsUnsigned( *attvalue, (std::numeric_limits< UInt32 >::max)(), value );
                if ( isSet )
                {
                    if ( isRepeated )
                        reflection->AddUInt32( msg, field, static_cast< UInt32 >( value ) );
                    else
                        reflection->SetUInt32( msg, field, static_cast< UInt32 >( value ) );
                }
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_UINT64:
            case google::protobuf::FieldDescriptor::TYPE_FIXED64:
            {
                UInt64 value = 0;
                isSet = VariantAsUnsigned( *attvalue, (std::numeric_limits< UInt64 >::max)(), value );
                if ( isSet )
                {
                    if ( isRepeated )
                        reflection->AddUInt64( msg, field, value );
                    else
                        reflection->SetUInt64( msg, field, value );
                }
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_FLOAT:
            {
                double value = 0;
                // a finite number beyond the range of a float has no value in one
                isSet = VariantAsDouble( *attvalue, value ) &&
                        !( fabs( value ) > (std::numeric_limits< float >::max)() && fabs( value ) <= (std::numeric_limits< double >::max)() );
                if ( isSet )
                {
                    if ( isRepeated )
                        reflection->AddFloat( msg, field, static_cast< float >( value ) );
                    else
                        reflection->SetFloat( msg, field, static_cast< float >( value ) );
                }
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_DOUBLE:
            {
                double value = 0;
                isSet = VariantAsDouble( *attvalue, value );
                if ( isSet )
                {
                    if ( isRepeated )
                        reflection->AddDouble( msg, field, value );
                    else
                        reflection->SetDouble( msg, field, value );
                }
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_BOOL:
            {
                bool value = false;
                isSet = VariantAsBool( *attvalue, value );
                if ( isSet )
                {
                    if ( isRepeated )
                        reflection->AddBool( msg, field, value );
                    else
                        reflection->SetBool( msg, field, value );
                }
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_STRING:
            case google::protobuf::FieldDescriptor::TYPE_BYTES:
            {
                std::string value;
                isSet = google::protobuf::FieldDescriptor::TYPE_STRING == field->type() ? VariantAsFieldText( *attvalue, value )
                                                                                        : VariantAsBytes( *attvalue, value );
                if ( isSet )
                {
                    if ( isRepeated )
                        reflection->AddString( msg, field, value );
                    else
                        reflection->SetString( msg, field, value );
                }
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_ENUM:
            {
                const google::protobuf::EnumValueDescriptor* enumValue = VariantAsEnumValue( *attvalue, field->enum_type() );
                isSet = GUCEF_NULL != enumValue;
                if ( isSet )
                {
                    if ( isRepeated )
                        reflection->AddEnum( msg, field, enumValue );
                    else
                        reflection->SetEnum( msg, field, enumValue );
                }
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_MESSAGE:
            {
                isSet = true;
                break;
            }
            default:
            {
                char errBuf[ 128 ];
                snprintf( errBuf, sizeof( errBuf ), "CResourceWritingInfo:SetFieldFromVariant: Unsupported field type: %d", static_cast< int >( field->type() ) );
                SetError( errBuf );
                return false;
            }
        }

        if ( isSet )
        {
            m_trackedFields[ msg ].insert( field->number() );
        }
        else
        {
            char warningBuf[ 512 ];
            snprintf( warningBuf, sizeof( warningBuf ),
                      "CResourceWritingInfo:SetFieldFromVariant: a value of variant type %d cannot be converted to the type of field \"%s\", the value is left out",
                      static_cast< int >( attvalue->containedType ),
                      field->full_name().c_str() );
            GUCEF_C_WARNING_LOG( g_libApi, GUCEF_LOGLEVEL_NORMAL, warningBuf );
        }
        return isSet;
    }

    bool SerializeToOutput( void )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_rootMessage || GUCEF_NULL == m_access )
        {
            SetError( "CResourceWritingInfo:SerializeToOutput: No message or access available" );
            return false;
        }

        std::string serialized;
        {
            google::protobuf::io::StringOutputStream rawOutput( &serialized );
            google::protobuf::io::CodedOutputStream codedOutput( &rawOutput );
            if ( !ForceSerializeMessage( m_rootMessage, &codedOutput ) )
            {
                SetError( "CResourceWritingInfo:SerializeToOutput: Failed to force-serialize message" );
                return false;
            }
        }

        if ( !serialized.empty() )
        {
            UInt32 bytesWritten = m_access->write( m_access, serialized.data(), 1, static_cast< UInt32 >( serialized.size() ) );
            if ( bytesWritten != static_cast< UInt32 >( serialized.size() ) )
            {
                SetError( "CResourceWritingInfo:SerializeToOutput: Failed to write serialized data to IOAccess" );
                return false;
            }
        }

        return true;
    }

    void TrackMessageField( google::protobuf::Message* parentMsg ,
                            const google::protobuf::FieldDescriptor* field )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != parentMsg && GUCEF_NULL != field )
            m_trackedFields[ parentMsg ].insert( field->number() );
    }

#ifdef GetMessage
#undef GetMessage
#endif

    bool ForceSerializeMessage( const google::protobuf::Message* msg               ,
                                google::protobuf::io::CodedOutputStream* output    )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == msg || GUCEF_NULL == output )
            return false;

        const google::protobuf::Descriptor* desc = msg->GetDescriptor();
        const google::protobuf::Reflection* refl = msg->GetReflection();
        if ( GUCEF_NULL == desc || GUCEF_NULL == refl )
            return false;

        // Look up which fields were explicitly set for this message
        GUCEF::map< const google::protobuf::Message*, GUCEF::set< int > >::const_iterator trackIt = m_trackedFields.find( msg );
        
        for ( int i = 0; i < desc->field_count(); ++i )
        {
            const google::protobuf::FieldDescriptor* field = desc->field( i );
            int fieldNum = field->number();

            if ( field->is_repeated() )
            {
                // Repeated fields: serialize if they have elements (added via reflection)
                int count = refl->FieldSize( *msg, field );
                if ( count > 0 )
                {
                    if ( field->is_map() )
                    {
                        // Map entries: each is a sub-message with key(1) and value(2)
                        for ( int j = 0; j < count; ++j )
                        {
                            const google::protobuf::Message& entry = refl->GetRepeatedMessage( *msg, field, j );
                            std::string entryData;
                            entry.SerializeToString( &entryData );
                            google::protobuf::internal::WireFormatLite::WriteBytes( fieldNum, entryData, output );
                        }
                    }
                    else if ( field->type() == google::protobuf::FieldDescriptor::TYPE_MESSAGE )
                    {
                        for ( int j = 0; j < count; ++j )
                        {
                            const google::protobuf::Message& subMsg = refl->GetRepeatedMessage( *msg, field, j );
                            std::string subSerialized;
                            {
                                google::protobuf::io::StringOutputStream subRaw( &subSerialized );
                                google::protobuf::io::CodedOutputStream subOut( &subRaw );
                                if ( !ForceSerializeMessage( &subMsg, &subOut ) )
                                    return false;
                            }
                            google::protobuf::internal::WireFormatLite::WriteBytes( fieldNum, subSerialized, output );
                        }
                    }
                    else
                    {
                        // Repeated scalar: write as packed (length-delimited) for proto3 compatibility
                        std::string packedData;
                        {
                            google::protobuf::io::StringOutputStream packedRaw( &packedData );
                            google::protobuf::io::CodedOutputStream packedOut( &packedRaw );
                            for ( int j = 0; j < count; ++j )
                            {
                                ForceSerializeScalarFieldPacked( msg, field, refl, &packedOut, j );
                            }
                        }
                        google::protobuf::internal::WireFormatLite::WriteBytes( fieldNum, packedData, output );
                    }
                }
            }
            else if ( field->type() == google::protobuf::FieldDescriptor::TYPE_MESSAGE )
            {
                // Singular message field: only write if explicitly tracked
                if ( trackIt != m_trackedFields.end() && 
                     trackIt->second.find( fieldNum ) != trackIt->second.end() )
                {
                    const google::protobuf::Message& subMsg = refl->GetMessage( *msg, field );
                    std::string subSerialized;
                    {
                        google::protobuf::io::StringOutputStream subRaw( &subSerialized );
                        google::protobuf::io::CodedOutputStream subOut( &subRaw );
                        if ( !ForceSerializeMessage( &subMsg, &subOut ) )
                            return false;
                    }
                    google::protobuf::internal::WireFormatLite::WriteBytes( fieldNum, subSerialized, output );
                }
            }
            else
            {
                // Singular scalar field: write if explicitly tracked (even if default value)
                if ( trackIt != m_trackedFields.end() && 
                     trackIt->second.find( fieldNum ) != trackIt->second.end() )
                {
                    ForceSerializeScalarField( msg, field, refl, output, -1 );
                }
            }
        }

        return true;
    }

    // Write scalar value without tag for packed encoding
    void ForceSerializeScalarFieldPacked( const google::protobuf::Message* msg                ,
                                          const google::protobuf::FieldDescriptor* field      ,
                                          const google::protobuf::Reflection* refl            ,
                                          google::protobuf::io::CodedOutputStream* output     ,
                                          int repeatedIndex                                    )
    {GUCEF_TRACE;

        switch ( field->type() )
        {
            case google::protobuf::FieldDescriptor::TYPE_INT32:
            {
                int32_t v = refl->GetRepeatedInt32( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteInt32NoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_INT64:
            {
                int64_t v = refl->GetRepeatedInt64( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteInt64NoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_UINT32:
            {
                uint32_t v = refl->GetRepeatedUInt32( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteUInt32NoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_UINT64:
            {
                uint64_t v = refl->GetRepeatedUInt64( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteUInt64NoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_SINT32:
            {
                int32_t v = refl->GetRepeatedInt32( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteSInt32NoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_SINT64:
            {
                int64_t v = refl->GetRepeatedInt64( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteSInt64NoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_FIXED32:
            {
                uint32_t v = refl->GetRepeatedUInt32( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteFixed32NoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_FIXED64:
            {
                uint64_t v = refl->GetRepeatedUInt64( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteFixed64NoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_SFIXED32:
            {
                int32_t v = refl->GetRepeatedInt32( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteSFixed32NoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_SFIXED64:
            {
                int64_t v = refl->GetRepeatedInt64( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteSFixed64NoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_FLOAT:
            {
                float v = refl->GetRepeatedFloat( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteFloatNoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_DOUBLE:
            {
                double v = refl->GetRepeatedDouble( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteDoubleNoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_BOOL:
            {
                bool v = refl->GetRepeatedBool( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteBoolNoTag( v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_ENUM:
            {
                int v = refl->GetRepeatedEnumValue( *msg, field, repeatedIndex );
                google::protobuf::internal::WireFormatLite::WriteEnumNoTag( v, output );
                break;
            }
            default:
                break;
        }
    }

    void ForceSerializeScalarField( const google::protobuf::Message* msg                ,
                                    const google::protobuf::FieldDescriptor* field      ,
                                    const google::protobuf::Reflection* refl            ,
                                    google::protobuf::io::CodedOutputStream* output     ,
                                    int repeatedIndex                                    )
    {GUCEF_TRACE;

        int fieldNum = field->number();
        bool isRepeated = ( repeatedIndex >= 0 );

        switch ( field->type() )
        {
            case google::protobuf::FieldDescriptor::TYPE_INT32:
            {
                int32_t v = isRepeated ? refl->GetRepeatedInt32( *msg, field, repeatedIndex ) : refl->GetInt32( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteInt32( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_INT64:
            {
                int64_t v = isRepeated ? refl->GetRepeatedInt64( *msg, field, repeatedIndex ) : refl->GetInt64( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteInt64( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_UINT32:
            {
                uint32_t v = isRepeated ? refl->GetRepeatedUInt32( *msg, field, repeatedIndex ) : refl->GetUInt32( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteUInt32( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_UINT64:
            {
                uint64_t v = isRepeated ? refl->GetRepeatedUInt64( *msg, field, repeatedIndex ) : refl->GetUInt64( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteUInt64( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_SINT32:
            {
                int32_t v = isRepeated ? refl->GetRepeatedInt32( *msg, field, repeatedIndex ) : refl->GetInt32( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteSInt32( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_SINT64:
            {
                int64_t v = isRepeated ? refl->GetRepeatedInt64( *msg, field, repeatedIndex ) : refl->GetInt64( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteSInt64( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_FIXED32:
            {
                uint32_t v = isRepeated ? refl->GetRepeatedUInt32( *msg, field, repeatedIndex ) : refl->GetUInt32( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteFixed32( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_FIXED64:
            {
                uint64_t v = isRepeated ? refl->GetRepeatedUInt64( *msg, field, repeatedIndex ) : refl->GetUInt64( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteFixed64( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_SFIXED32:
            {
                int32_t v = isRepeated ? refl->GetRepeatedInt32( *msg, field, repeatedIndex ) : refl->GetInt32( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteSFixed32( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_SFIXED64:
            {
                int64_t v = isRepeated ? refl->GetRepeatedInt64( *msg, field, repeatedIndex ) : refl->GetInt64( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteSFixed64( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_FLOAT:
            {
                float v = isRepeated ? refl->GetRepeatedFloat( *msg, field, repeatedIndex ) : refl->GetFloat( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteFloat( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_DOUBLE:
            {
                double v = isRepeated ? refl->GetRepeatedDouble( *msg, field, repeatedIndex ) : refl->GetDouble( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteDouble( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_BOOL:
            {
                bool v = isRepeated ? refl->GetRepeatedBool( *msg, field, repeatedIndex ) : refl->GetBool( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteBool( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_STRING:
            {
                std::string v = isRepeated ? refl->GetRepeatedString( *msg, field, repeatedIndex ) : refl->GetString( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteString( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_BYTES:
            {
                std::string v = isRepeated ? refl->GetRepeatedString( *msg, field, repeatedIndex ) : refl->GetString( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteBytes( fieldNum, v, output );
                break;
            }
            case google::protobuf::FieldDescriptor::TYPE_ENUM:
            {
                int v = isRepeated ? refl->GetRepeatedEnumValue( *msg, field, repeatedIndex ) : refl->GetEnumValue( *msg, field );
                google::protobuf::internal::WireFormatLite::WriteEnum( fieldNum, v, output );
                break;
            }
            default:
                break;
        }
    }

    CResourceWritingInfo( void ) 
        : m_access( GUCEF_NULL ) 
        , m_codecInfo( GUCEF_NULL )
        , m_rootMessage( GUCEF_NULL )
        , m_contextStack()
        , m_trackedFields()
        , m_hasError( false )
        , m_errorMessage()
    {GUCEF_TRACE;
            
    }

    ~CResourceWritingInfo( void )
    {GUCEF_TRACE;

        delete m_rootMessage;
        m_rootMessage = GUCEF_NULL;
    }

    private:

    CResourceWritingInfo( const CResourceWritingInfo& );
    CResourceWritingInfo& operator=( const CResourceWritingInfo& );
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DSTOREPLUGIN_PROTOBUF_CRESOURCEWRITINGINFO_H ? */
