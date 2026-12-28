
#include <string>
#include <thread>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/time.h>

static std::string field(const std::string& s,const std::string& key) {
 size_t p=s.find(key); if(p==s.npos)return ""; p+=key.size(); size_t e=s.find('\n',p);
 std::string v=s.substr(p,e-p); while(!v.empty()&&(v.back()=='\r'||v.back()==' '))v.pop_back(); while(!v.empty()&&v.front()==' ')v.erase(0,1); return v;
}
static std::string tag(const std::string& s,const std::string& t) {
 std::string a="<"+t+">",b="</"+t+">"; size_t p=s.find(a); if(p==s.npos)return ""; p+=a.size(); size_t e=s.find(b,p); return e==s.npos?"":s.substr(p,e-p);
}
struct URL { std::string host,path; int port; };
static bool parse(const std::string& s,URL& u) {
 if(s.compare(0,7,"http://"))return false; size_t p=s.find('/',7); std::string h=s.substr(7,p==s.npos?s.npos:p-7);
 size_t c=h.find(':'); u.host=h.substr(0,c); u.port=c==h.npos?80:atoi(h.c_str()+c+1); u.path=p==s.npos?"/":s.substr(p); return !u.host.empty()&&u.port>0&&u.port<65536;
}
static std::string http(const URL& u,const std::string& method,const std::string& body,const std::string& action,int& status,std::string& local) {
 status=0; struct addrinfo hint={},*ai=0; hint.ai_family=AF_INET; hint.ai_socktype=SOCK_STREAM;
 char port[16]; snprintf(port,sizeof(port),"%d",u.port); if(getaddrinfo(u.host.c_str(),port,&hint,&ai))return "";
 int fd=-1; for(auto p=ai;p;p=p->ai_next){fd=socket(p->ai_family,p->ai_socktype,p->ai_protocol);if(fd<0)continue;
 timeval tv={3,0}; setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&tv,sizeof(tv)); setsockopt(fd,SOL_SOCKET,SO_SNDTIMEO,&tv,sizeof(tv));
 if(!connect(fd,p->ai_addr,p->ai_addrlen))break; close(fd);fd=-1;} freeaddrinfo(ai); if(fd<0)return "";
 sockaddr_in sa={}; socklen_t sl=sizeof(sa); if(!getsockname(fd,(sockaddr*)&sa,&sl)){char b[INET_ADDRSTRLEN]; if(inet_ntop(AF_INET,&sa.sin_addr,b,sizeof(b)))local=b;}
 std::string req=method+" "+u.path+" HTTP/1.1\r\nHost: "+u.host+":"+port+"\r\nConnection: close\r\n";
 if(!body.empty())req+="Content-Type: text/xml; charset=\"utf-8\"\r\nSOAPAction: \""+action+"\"\r\nContent-Length: "+std::to_string(body.size())+"\r\n";
 req+="\r\n"+body; size_t sent=0; while(sent<req.size()){ssize_t n=send(fd,req.data()+sent,req.size()-sent,0);if(n<=0){close(fd);return "";}sent+=n;}
 std::string out; char buf[4096]; ssize_t n; while((n=recv(fd,buf,sizeof(buf),0))>0){out.append(buf,n);if(out.size()>1048576)break;} close(fd);
 if(out.compare(0,5,"HTTP/"))return ""; size_t sp=out.find(' '); if(sp!=out.npos)status=atoi(out.c_str()+sp+1); size_t sep=out.find("\r\n\r\n"); if(sep==out.npos)return "";
 std::string headers=out.substr(0,sep), data=out.substr(sep+4);
 if(headers.find("chunked")!=headers.npos||headers.find("Chunked")!=headers.npos){std::string decoded;size_t p=0;while(p<data.size()){size_t e=data.find("\r\n",p);if(e==data.npos)break;char* end=0;unsigned long len=strtoul(data.c_str()+p,&end,16);if(end==data.c_str()+p||!len)break;p=e+2;if(len>data.size()-p)break;decoded.append(data,p,len);p+=len+2;}return decoded;}
 return data;
}
static bool mapping(int port) {
 int fd=socket(AF_INET,SOCK_DGRAM,0); if(fd<0)return false;
 timeval tv={3,0}; setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&tv,sizeof(tv));
 sockaddr_in dst={}; dst.sin_family=AF_INET;dst.sin_port=htons(1900);inet_pton(AF_INET,"239.255.255.250",&dst.sin_addr);
 const char *msg="M-SEARCH * HTTP/1.1\r\nHOST: 239.255.255.250:1900\r\nMAN: \"ssdp:discover\"\r\nMX: 2\r\nST: urn:schemas-upnp-org:device:InternetGatewayDevice:1\r\n\r\n";
 if(sendto(fd,msg,strlen(msg),0,(sockaddr*)&dst,sizeof(dst))<0){close(fd);return false;}
 std::string location; for(int i=0;i<8&&!location.size();i++){char b[8192];ssize_t n=recv(fd,b,sizeof(b)-1,0);if(n<=0)break;b[n]=0;std::string r(b);size_t p=r.find("LOCATION:");if(p==r.npos)p=r.find("Location:");if(p==r.npos)p=r.find("location:");if(p!=r.npos)location=field(r.substr(p),r.substr(p,9));} close(fd);
 URL base; if(!parse(location,base))return false; int status;std::string local;std::string xml=http(base,"GET","","",status,local);if(status!=200||local.empty())return false;
 std::string service,control; size_t pos=0;
 while((pos=xml.find("<service>",pos))!=xml.npos){size_t e=xml.find("</service>",pos);if(e==xml.npos)break;std::string part=xml.substr(pos,e-pos);std::string t=tag(part,"serviceType");if(t.find(":WANIPConnection:")!=t.npos||t.find(":WANPPPConnection:")!=t.npos){service=t;control=tag(part,"controlURL");break;}pos=e+10;}
 if(service.empty()||control.empty())return false;
 URL target=base; if(control.compare(0,7,"http://")==0){if(!parse(control,target))return false;}else if(control[0]=='/')target.path=control;else {size_t slash=base.path.rfind('/');target.path=base.path.substr(0,slash+1)+control;}
 std::string body="<?xml version=\"1.0\"?><s:Envelope xmlns:s=\"http://schemas.xmlsoap.org/soap/envelope/\" s:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\"><s:Body><u:AddPortMapping xmlns:u=\""+service+"\"><NewRemoteHost></NewRemoteHost><NewExternalPort>"+std::to_string(port)+"</NewExternalPort><NewProtocol>TCP</NewProtocol><NewInternalPort>"+std::to_string(port)+"</NewInternalPort><NewInternalClient>"+local+"</NewInternalClient><NewEnabled>1</NewEnabled><NewPortMappingDescription>Mednafen Server</NewPortMappingDescription><NewLeaseDuration>0</NewLeaseDuration></u:AddPortMapping></s:Body></s:Envelope>";
 http(target,"POST",body,service+"#AddPortMapping",status,local);return status==200;
}
void StartUPnP(int port) {
 std::thread([port](){for(;;){if(mapping(port)){printf("UPnP: TCP %d mapped successfully (permanent lease).\n",port);fflush(stdout);std::this_thread::sleep_for(std::chrono::minutes(30));continue;}printf("UPnP: TCP %d mapping unavailable; retrying in 5 minutes.\n",port);fflush(stdout);std::this_thread::sleep_for(std::chrono::minutes(5));}}).detach();
}
