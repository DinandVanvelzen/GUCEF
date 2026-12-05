/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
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

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H
#define GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CSECUREBUFFER_H
#include "gucefCORE_CSecureBuffer.h"
#define GUCEF_CORE_CSECUREBUFFER_H
#endif /* GUCEF_CORE_CSECUREBUFFER_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_MACROS_H
#include "pluginglueEPIC_macros.h"
#define GUCEF_PLUGINGLUE_EPIC_MACROS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The arguments with which the Epic Games launcher starts a game, read from the text of a command line.
 *
 *  The names and what they mean, from [EOS docs] (the Epic Online Services developer documentation: Epic Account Services,
 *  login with an exchange code, and the arguments the launcher gives a game it starts); where the documentation names an
 *  argument but not its use here, the use is the plain one of the name. Every name is read without regard to case, the first
 *  occurrence of a name counts:
 *      -epicapp=<AppName>          the app that was started: the launcher's id of it. Its presence is what makes IsLaunchedByEpic() true  [EOS docs; the
 *                                  presence as the marker of a launch by the launcher is UNVERIFIED: owner to check in the partner portal]
 *      -epicenv=<name>             the environment of the Epic backend, for example Prod                                                  [EOS docs]
 *      -epicusername=<name>        the display name of the user who started the game                                                      [EOS docs]
 *      -epicuserid=<id>            the Epic account id of that user                                                                       [EOS docs]
 *      -epiclocale=<locale>        the language of the launcher                                                                           [EOS docs]
 *      -AUTH_TYPE=exchangecode     how the game logs in without asking: with the exchange code in -AUTH_PASSWORD                          [EOS docs]
 *      -AUTH_LOGIN=<text>          the login name of that login; the launcher gives "unused" for an exchange code                         [EOS docs]
 *      -AUTH_PASSWORD=<secret>     the exchange code: a SECRET, see below                                                                 [EOS docs]
 *      -EpicPortal                 the game was started by the launcher portal; a flag without a value                                    [EOS docs]
 *
 *  Splitting follows the rules of CommandLineToArgvW(): arguments are separated by blanks, double quotes group (also in the
 *  middle of an argument, so -epicusername="A B" and "-epicusername=A B" are the same), a backslash before a quote
 *  escapes it. What is not an argument of the list above is ignored, so the program name, other arguments and a command line that has none of
 *  them give nothing. Texts are cleaned of control characters and limited in length; a command line over MaxCommandLineBytes is not read.
 *
 *  THE SECRET. The value of -AUTH_PASSWORD never becomes a string of this class: it is copied straight from the text into a
 *  CORE::CSecureBuffer (fixed size, wiped when it is cleared, replaced or destroyed, no stream operator, no conversion to a
 *  string), the buffers the splitting works in are CSecureBuffers too, and this class logs nothing at all. A caller that
 *  has to log a command line uses RedactSecrets(), and wipes the text it read the command line from (CORE::SecureWipeString()).
 *  A secret longer than MaxSecretBytes is not kept (IsAuthPasswordRejected()).
 */
class GUCEF_PLUGINGLUE_EPIC_EXPORT_CPP CEpicLaunchArguments
{
    public:

    static const UInt32 MaxCommandLineBytes = 32 * 1024;
    static const UInt32 MaxTokenBytes = 2048;
    static const UInt32 MaxValueBytes = 1024;
    static const UInt32 MaxSecretBytes = 512;

    CORE::CString appName;          /**< -epicapp */
    CORE::CString environment;      /**< -epicenv */
    CORE::CString userName;         /**< -epicusername */
    CORE::CString userId;           /**< -epicuserid */
    CORE::CString locale;           /**< -epiclocale */
    CORE::CString authType;         /**< -AUTH_TYPE */
    CORE::CString authLogin;        /**< -AUTH_LOGIN */
    bool epicPortal;                /**< -EpicPortal */

    CEpicLaunchArguments( void );

    CEpicLaunchArguments( const CEpicLaunchArguments& src );

    ~CEpicLaunchArguments();

    CEpicLaunchArguments& operator=( const CEpicLaunchArguments& src );

    /** Forgets everything, and wipes the secret */
    void Clear( void );

    /** Replaces what is known with what the command line has. True when the command line has at least one of the arguments above */
    bool Parse( const CORE::CString& commandLine );

    /** The launcher started this process: -epicapp is there and names an app */
    bool IsLaunchedByEpic( void ) const;

    /** -AUTH_PASSWORD was there and is kept */
    bool HasAuthPassword( void ) const;

    /** -AUTH_PASSWORD was there and was longer than MaxSecretBytes, so it was not kept */
    bool IsAuthPasswordRejected( void ) const;

    /** The login is the one of an exchange code: -AUTH_TYPE is exchangecode and there is a secret to go with it */
    bool HasExchangeCode( void ) const;

    /** The secret; empty when there is none. Handle it as a secret: copy it only into storage that is wiped */
    const CORE::CSecureBuffer& GetAuthPassword( void ) const;

    /** The command line with the value of -AUTH_PASSWORD replaced by three asterisks, and nothing else changed; safe to log */
    static CORE::CString RedactSecrets( const CORE::CString& commandLine );

    private:

    bool m_authPasswordRejected;
    CORE::CSecureBuffer m_authPassword;
};


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H ? */
