#include "library/source/unittest/test_data_handling/file_test_data_source.hpp"

#include <boost/scoped_ptr.hpp>

UNNAMED_NAMESPACE_BEGIN;

inline bool read(::std::istream & stream, unsigned long & target)
{
    unsigned char target_buf[4];
    stream.read(reinterpret_cast<char*>(target_buf),4);

    target
	=static_cast<unsigned long>(target_buf[0])
	+static_cast<unsigned long>(target_buf[1])*256
	+static_cast<unsigned long>(target_buf[2])*256*256
	+static_cast<unsigned long>(target_buf[3])*256*256*256;
    
    return stream.good();
}

inline void write(::std::ostream & stream, unsigned long source)
{
    unsigned char source_buf[4];
    source_buf[0]=static_cast<unsigned char>(source & 255); source>>=8;
    source_buf[1]=static_cast<unsigned char>(source & 255); source>>=8;
    source_buf[2]=static_cast<unsigned char>(source & 255); source>>=8;
    source_buf[3]=static_cast<unsigned char>(source);

    stream.write(reinterpret_cast<char*>(source_buf),4);
}

inline bool read(::std::istream & stream, ::std::string & target)
{
    unsigned long length;
    if(!read(stream,length)) return false;
    
    ::boost::scoped_ptr<char>  target_buffer(new char[length]);
    stream.read(target_buffer.get(),length);
    if(!stream.good()) return false;
    
    target= ::std::string(target_buffer.get(),length);
    return true;
}


inline void write(::std::ostream & stream, ::std::string const & source)
{
    write(stream,source.size());
    stream.write(source.data(),source.size());
}


inline bool read(::std::istream & stream, ::std::map< ::std::string, ::std::string> & target)
{
    unsigned long size;
    if(!read(stream,size)) return false;
    unsigned long i;
    for(i=0;i<size;++i){
	::std::pair< ::std::string, ::std::string> id_value_pair;
	if(!read(stream,id_value_pair.first)) return false;
	if(!read(stream,id_value_pair.second)) return false;
	target.insert(id_value_pair);
    }
    return true;
}

inline void write(::std::ostream & stream, ::std::map< ::std::string, ::std::string> const & source)
{
    typedef ::std::map< ::std::string, ::std::string> data_t;
    data_t::const_iterator current(source.begin());
    data_t::const_iterator const end(source.end());
    
    write(stream,static_cast<unsigned long>(source.size()));

    for(;current!=end;++current){
	write(stream,current->first);
	write(stream,current->second);
    }
}


UNNAMED_NAMESPACE_END;

DIAGNOSTICS_NAMESPACE_BEGIN;
UNITTEST_NAMESPACE_BEGIN;

File_Test_Data_Source::File_Test_Data_Source() 
    throw()
    : m_initialized(false)
{
}


File_Test_Data_Source::~File_Test_Data_Source() 
    throw()
{
}

void File_Test_Data_Source::init(::std::string const & file_name) 
    throw()
{
    m_data=data_t();
    m_initialized=true;
    m_modified=false;
    m_file_name=file_name;
}


void File_Test_Data_Source::load(::std::string const & file_name) 
    throw(Test_System_Exception)
{
    ::std::ifstream file(file_name.c_str());
    if(!file.good()) throw Test_System_Exception("Could not open " + file_name);

    int const header_length=512;
    char header[header_length];
    for(int i=0;i<512;++i) header[i]='c';
    file.read(header,header_length);
    if(!file.good()) throw Test_System_Exception("Error while reading " + file_name);

    data_t new_data;
    if(!read(file,new_data)) throw Test_System_Exception("Error while reading " + file_name);

    m_initialized=false;
    m_file_name=file_name;
    ::std::swap(m_data,new_data);
    m_initialized=true;
    m_modified=false;
}



void File_Test_Data_Source::save(::std::string const & file_name) 
    throw(Test_System_Exception)
{
    if(!m_initialized) throw Test_System_Exception("Attempt to save an uninitialized File_Test_Data_Source");

    // unmodified file
    if(!m_modified && file_name==m_file_name) return;
    
    ::std::ofstream file(file_name.c_str());
    if(!file.good()) throw Test_System_Exception("Could not open " + file_name);

    int const header_length=512;
    char header[header_length];
    for(int i=0;i<512;++i) header[i]='c';
    file.write(header,header_length);
    if(!file.good()) throw Test_System_Exception("Error while writing " + file_name);

    write(file,m_data);

    if(!file.good()) throw Test_System_Exception("Error while writing " + file_name);

    m_file_name=file_name;
    m_modified=false;
}


bool File_Test_Data_Source::exists_entry(::std::string const & id) const 
    throw(Test_System_Exception)
{
    if(!m_initialized) throw Test_System_Exception("Uninitialized File_Test_Data_Source");
    
    return m_data.end()!=m_data.find(id);
}


::std::string const & File_Test_Data_Source::get_entry(::std::string const & id) const 
    throw(Test_System_Exception,
	  Test_Exception)
{
    if(!m_initialized) throw Test_System_Exception("Uninitialized File_Test_Data_Source");
    if(!exists_entry(id)) throw Test_Exception("Entry with ID: "+id+" does not exist");

    return m_data.find(id)->second;
}

void File_Test_Data_Source::set_entry(::std::string const & id, ::std::string const & value) 
    throw(Test_System_Exception)
{
    if(!m_initialized) throw Test_System_Exception("Uninitialized File_Test_Data_Source");
    m_data[id]=value;
    m_modified=true;
}





UNITTEST_NAMESPACE_END;
DIAGNOSTICS_NAMESPACE_END;

