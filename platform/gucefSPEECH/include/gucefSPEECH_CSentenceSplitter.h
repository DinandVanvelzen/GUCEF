/*
 *  gucefSPEECH: GUCEF module providing speech recognition and speech synthesis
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

#ifndef GUCEF_SPEECH_CSENTENCESPLITTER_H
#define GUCEF_SPEECH_CSENTENCESPLITTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_SPEECH_MACROS_H
#include "gucefSPEECH_macros.h"
#define GUCEF_SPEECH_MACROS_H
#endif /* GUCEF_SPEECH_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Cuts a text that arrives in pieces, such as a streamed answer, into pieces that can be spoken one by one: sentences,
 *  where the first one may already end at a comma, semicolon or colon so that speech starts sooner. The pieces it gives
 *  are CSpeakableText::Clean()ed and have words. The same text gives the same pieces however it is cut up on the way
 *  in. It cuts only at ASCII punctuation and spaces, so never inside a UTF-8 sequence.
 */
class GUCEF_SPEECH_EXPORT_CPP CSentenceSplitter
{
    public:

    /**
     *  @param firstClauseChars  the first piece may end at , ; : once it is this long
     *  @param maximumChars      text without an end of sentence is cut at the last space before this length
     */
    CSentenceSplitter( UInt32 firstClauseChars = 30, UInt32 maximumChars = 280 );
    ~CSentenceSplitter();

    /** Forgets the text so far: the next piece is a first one again */
    void Reset( void );

    /** The next part of the text; the pieces that are complete are appended to 'ready' */
    void Push( const CORE::CString& part, CORE::CString::StringVector& ready );

    /** The text has ended: what is left is appended to 'ready' */
    void Flush( CORE::CString::StringVector& ready );

    private:

    CORE::CString m_pending;
    UInt32 m_firstClauseChars;
    UInt32 m_maximumChars;
    UInt32 m_piecesGiven;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_CSENTENCESPLITTER_H ? */
