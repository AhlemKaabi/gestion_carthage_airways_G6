

CC = gcc
CFLAGS = -g -Wall `pkg-config --cflags gtk+-2.0`
LIBS = `pkg-config --libs gtk+-2.0`


OBJ_COMMUN = main.o interface.o callbacks.o support.o outils.o auth.o


MOD_PASSAGERS =

MOD_VOLS =

MOD_RESERVATIONS =

MOD_PERSONNEL =

MOD_AVIONS =

MOD_AEROPORTS = aeroport.o aeroport_ui.o aeroport_vol.o aeroport_vol_ui.o

OBJ = $(OBJ_COMMUN) $(MOD_PASSAGERS) $(MOD_VOLS) $(MOD_RESERVATIONS) \
      $(MOD_PERSONNEL) $(MOD_AVIONS) $(MOD_AEROPORTS)


carthage_app: $(OBJ)
	$(CC) -o carthage_app $(OBJ) $(LIBS)

main.o: main.c interface.h support.h
	$(CC) $(CFLAGS) -c main.c

interface.o: interface.c interface.h callbacks.h support.h
	$(CC) $(CFLAGS) -c interface.c

callbacks.o: callbacks.c callbacks.h interface.h support.h ecrans.h outils.h auth.h aeroport.h aeroport_ui.h aeroport_vol_ui.h
	$(CC) $(CFLAGS) -c callbacks.c

support.o: support.c support.h
	$(CC) $(CFLAGS) -c support.c

outils.o: outils.c outils.h support.h
	$(CC) $(CFLAGS) -c outils.c

auth.o: auth.c auth.h
	$(CC) $(CFLAGS) -c auth.c



clean:
	rm -f *.o carthage_app

aeroport.o: aeroport.c aeroport.h
	$(CC) $(CFLAGS) -c aeroport.c

aeroport_ui.o: aeroport_ui.c aeroport_ui.h aeroport.h support.h aeroport_vol.h
	$(CC) $(CFLAGS) -c aeroport_ui.c

aeroport_vol.o: aeroport_vol.c aeroport_vol.h aeroport.h
	$(CC) $(CFLAGS) -c aeroport_vol.c

aeroport_vol_ui.o: aeroport_vol_ui.c aeroport_vol_ui.h aeroport_vol.h aeroport.h interface.h support.h
	$(CC) $(CFLAGS) -c aeroport_vol_ui.c
