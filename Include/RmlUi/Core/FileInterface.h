#pragma once

#include "Header.h"
#include "Traits.h"
#include "Types.h"

namespace Rml {

/**
    The abstract base class for application-specific file I/O.

    By default, RmlUi will use a file interface implementing the standard C file functions. If this is not sufficient,
    or your application wants more control over file I/O, this class should be derived, instanced, and installed
    through Rml::SetFileInterface() before you initialise RmlUi.
 */

class RMLUICORE_API FileInterface : public NonCopyMoveable {
public:
	FileInterface();
	virtual ~FileInterface();

	/// Opens a file.
	/// @param path The path to the file to open.
	/// @return A valid file handle, or nullptr on failure
	virtual FileHandle Open(const String& path) = 0;
	/// Closes a previously opened file.
	/// @param file The file handle previously opened through Open().
	virtual void Close(FileHandle file) = 0;

	/// Reads data from a previously opened file.
	/// @param buffer The buffer to be read into.
	/// @param size The number of bytes to read into the buffer.
	/// @param file The handle of the file.
	/// @return The total number of bytes read into the buffer.
	virtual size_t Read(void* buffer, size_t size, FileHandle file) = 0;
	/// Seeks to a point in a previously opened file.
	/// @param file The handle of the file to seek.
	/// @param offset The number of bytes to seek.
	/// @param origin One of either SEEK_SET (seek from the beginning of the file), SEEK_END (seek from the end of the file) or SEEK_CUR (seek from
	/// the current file position).
	/// @return True if the operation completed successfully, false otherwise.
	virtual bool Seek(FileHandle file, long offset, int origin) = 0;
	/// Returns the current position of the file pointer.
	/// @param file The handle of the file to be queried.
	/// @return The number of bytes from the origin of the file.
	virtual size_t Tell(FileHandle file) = 0;

	/// Returns the length of the file.
	/// The default implementation uses Seek & Tell.
	/// @param file The handle of the file to be queried.
	/// @return The length of the file in bytes.
	virtual size_t Length(FileHandle file);

	/// Load and return a file.
	/// @param path The path to the file to load.
	/// @param out_data The string contents of the file.
	/// @return True on success.
	virtual bool LoadFile(const String& path, String& out_data);

	/// Returns the domain paths name files in now. An application may let one path name a different
	/// file at different times, such as a game's and its menu's archives mounted side by side. RmlUi
	/// keeps what it caches from files (style sheets, templates and their names, file textures) apart
	/// per domain, each under the domain current when it resolves the path, so each domain finds its
	/// own. The default is one domain, 0.
	virtual int GetDomain();
	/// Makes a domain current and returns the one current before. RmlUi calls it only around loading a
	/// file texture in the domain it was registered in, when that is not the current one.
	virtual int SetDomain(int domain);
};

} // namespace Rml
